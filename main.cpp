#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 100
#define EXTRACT_SIZE 10

void generate_random(int* arr, int size, int min, int max) {
    srand((unsigned int)time(NULL));

    for (int i = 0; i < size; i++) {
        *(arr + i) = rand() % (max - min + 1) + min;
    }
}

void calculate_statistics(int* ptr, int size) {
    long long sum = 0;
    double sum_of_squares = 0.0;
    double mean, variance, std_deviation;

    printf("\n[2. 추출된 %d개의 정수 및 총합 계산]\n", size);
    printf("추출된 정수: ");
    for (int i = 0; i < size; i++) {
        int value = ptr[i];
        sum += value;
        sum_of_squares += (double)value * value;
        printf("%d", value);
        if (i < size - 1) {
            printf(", ");
        }
    }
    printf("\n");

    mean = (double)sum / size;
    variance = (sum_of_squares / size) - (mean * mean);
    std_deviation = sqrt(variance);

    printf("\n==== 통계 결과 ====\n");
    printf("총합: %lld\n", sum);
    printf("평균: %.2f\n", mean);
    printf("분산: %.2f\n", variance);
    printf("표준편차: %.2f\n", std_deviation);
}


int main(void) {
    int numbers[ARRAY_SIZE];
    int min, max;
    int start_index, end_index;

    printf("난수 생성 범위 (min max): ");
    scanf("%d %d", &min, &max);

    generate_random(numbers, ARRAY_SIZE, min, max);

    while (1) {
        printf("추출할 인덱스 범위 (예: 10 19, 총 10개여야 함): ");
        scanf("%d %d", &start_index, &end_index);

        if (end_index - start_index + 1 != EXTRACT_SIZE) {
            printf("❗ 오류: 범위의 크기는 정확히 %d개여야 합니다.\n", EXTRACT_SIZE);
        }
        else if (start_index < 0 || end_index >= ARRAY_SIZE) {
            printf("❗ 오류: 인덱스가 유효 범위를 벗어납니다 (0 ~ %d).\n", ARRAY_SIZE - 1);
        }
        else {
            break;
        }
    }

    printf("\n=\n");
    printf("[1. 생성된 전체 100개 난수 목록]\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%3d", numbers[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("=\n");

    calculate_statistics(&numbers[start_index], EXTRACT_SIZE);

    printf("\n프로그램 종료.\n");
    return 0;
}