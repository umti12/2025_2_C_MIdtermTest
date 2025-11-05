#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h> // for exit()
#include <string.h> // for strcspn(), sscanf()

// 학생 정보를 저장할 구조체 정의
typedef struct {
    char name[100];
    int atk;
    int def;
    int hp;
} Student;

int main() {

    // 0. 변수 및 파일 포인터 선언
    Student students[10]; // 총 10명의 학생 데이터
    int student_count = 0;
    char buffer[256];     // 파일에서 한 줄 읽기용 버퍼

    FILE* fp_in = NULL;
    FILE* fp_out = NULL;

    // 1. 입력 파일 열기 (students.csv)
    fp_in = fopen("students.csv", "r");
    if (fp_in == NULL) {
        printf("오류: students.csv 파일을 열 수 없습니다.\n");
        return 1; // 프로그램 비정상 종료
    }

    // 2. 출력 파일 열기 (Test.txt)
    fp_out = fopen("Test.txt", "w");
    if (fp_out == NULL) {
        printf("오류: Test.txt 파일을 생성할 수 없습니다.\n");
        fclose(fp_in); // 이미 연 파일은 닫기
        return 1;
    }

    // 3. CSV 파일 읽기
    // 10줄을 읽어와서 students 배열에 저장
    while (student_count < 10 && fgets(buffer, sizeof(buffer), fp_in) != NULL) {
        // sscanf를 사용하여 쉼표로 구분된 데이터 파싱
        sscanf(buffer, "%[^,],%d,%d,%d",
            students[student_count].name,
            &students[student_count].atk,
            &students[student_count].def,
            &students[student_count].hp);
        student_count++;
    }
    fclose(fp_in); // 입력 파일 닫기

    // (만약을 위한 방어 코드) 10명을 다 못 읽었을 경우
    if (student_count != 10) {
        printf("경고: 10명의 학생 정보를 모두 읽지 못했습니다. (읽은 수: %d)\n", student_count);
        // 이 시험 문제에서는 10명이라고 고정했으므로, 
        // 10명이 아니면 3번째/8번째 접근 시 오류가 날 수 있음.
        // 여기서는 일단 계속 진행한다고 가정합니다.
    }

    // --- 처리 요구사항 (Test.txt에 출력) ---

    // (1) 학번과 이름 입력받고 출력
    long student_id;
    char student_name[100];

    printf("학번을 입력하세요: ");
    scanf("%ld", &student_id);

    // scanf가 %ld 입력 후 버퍼에 남긴 줄바꿈(\n) 문자를 제거
    while (getchar() != '\n');

    printf("이름을 입력하세요: ");
    fgets(student_name, sizeof(student_name), stdin);
    // fgets는 줄바꿈 문자도 함께 읽으므로, 이를 제거
    student_name[strcspn(student_name, "\n")] = 0;

    fprintf(fp_out, "%ld : %s\n", student_id, student_name);

    // (2) 가장 공격력이 높은 사람 출력
    int max_atk = -1;
    int max_atk_index = 0;
    for (int i = 0; i < student_count; i++) {
        if (students[i].atk > max_atk) {
            max_atk = students[i].atk;
            max_atk_index = i;
        }
    }
    fprintf(fp_out, "가장 공격력이 높은 사람: %s (ATK=%d)\n",
        students[max_atk_index].name, students[max_atk_index].atk);

    // (3) 3번째 사람 정보 출력 (배열 인덱스는 3)
    fprintf(fp_out, "3번째: %s HP=%d\n", students[3].name, students[3].hp);

    // (4) 8번째 사람 정보 출력 (배열 인덱스는 8)
    fprintf(fp_out, "8번째: %s HP=%d\n", students[8].name, students[8].hp);

    // (5) 3번째 vs 8번째 전투 시뮬레이션
    Student p3 = students[3];
    Student p8 = students[8];

    // 피해 계산: max(0, 상대 공격력 - 내 방어력)
    // [수정됨] p8.def -> p3.def로 변경
    int dmg_to_3 = (p8.atk - p3.def > 0) ? (p8.atk - p3.def) : 0;
    int dmg_to_8 = (p3.atk - p8.def > 0) ? (p3.atk - p8.def) : 0;

    if (dmg_to_3 == 0 && dmg_to_8 == 0) {
        // 둘 다 피해가 0이면 즉시 무승부
        fprintf(fp_out, "3번째 vs 8번째: 무승부\n");
    }
    else if (dmg_to_8 == 0) {
        // 3번만 피해를 입으므로 8번 승리 (3번이 0 피해)
        // [수정됨] 승자인 p8.name 출력
        fprintf(fp_out, "3번째 vs 8번째 승자: %s\n", p8.name);
    }
    else if (dmg_to_3 == 0) {
        // 8번만 피해를 입으므로 3번 승리 (8번이 0 피해)
        // [수정됨] 승자인 p3.name 출력
        fprintf(fp_out, "3번째 vs 8번째 승자: %s\n", p3.name);
    }
    else {
        // 둘 다 피해를 입는 경우: 몇 턴 만에 죽는지 계산
        // (HP / 피해량)의 올림 값 계산 (정수 나눗셈 트릭)
        int turns_to_ko_3 = (p3.hp + dmg_to_3 - 1) / dmg_to_3;
        int turns_to_ko_8 = (p8.hp + dmg_to_8 - 1) / dmg_to_8;

        if (turns_to_ko_3 > turns_to_ko_8) {
            // 3번이 더 오래 버팀 (턴 수가 많음) -> 3번 승리
            fprintf(fp_out, "3번째 vs 8번째 승자: %s\n", p3.name);
        }
        else if (turns_to_ko_8 > turns_to_ko_3) {
            // 8번이 더 오래 버팀 -> 8번 승리
            fprintf(fp_out, "3번째 vs 8번째 승자: %s\n", p8.name);
        }
        else {
            // 버티는 턴이 같음 -> 무승부
            fprintf(fp_out, "3번째 vs 8번째: 무승부\n");
        }
    }

    // (6) 마지막 줄 그대로 출력
    fprintf(fp_out, "교수님 시험문제 너무 쉽습니다. 담주에 더 어렵게 내주세요\n");

    // 4. 출력 파일 닫기
    fclose(fp_out);

    printf("완료. Test.txt 파일이 생성되었습니다.\n");

    return 0; // 정상 종료
}