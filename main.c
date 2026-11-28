/*
 * Студент: Пылинский Даниил Максимович
 * Группа: ПИ 1-1
 * Домашнее задание № 2 (Вариант 3: Диапазон включительно 60..80)
 * Назначение: Журнал результатов с загрузкой из файла, статистикой, поиском и сохранением
 */

#include <stdio.h>

#define MAX_RECORDS 100

typedef struct {
    int id;
    int score;
} Result;

int isDuplicateId(const Result data[], int size, int id) {
    for (int i = 0; i < size; i++) {
        if (data[i].id == id) {
            return 1;
        }
    }
    return 0;
}

int loadResults(const char *filename, Result data[], int *size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    *size = 0;
    int id, score;

    while (1) {
        int readCount = fscanf(file, "%d", &id);
        if (readCount == EOF) {
            break;
        }
        if (readCount != 1) {
            fclose(file);
            return 0;
        }
        if (fscanf(file, "%d", &score) != 1) {
            fclose(file);
            return 0;
        }
        if (id < 1 || id > 9999 || score < 0 || score > 100) {
            fclose(file);
            return 0;
        }
        if (isDuplicateId(data, *size, id)) {
            fclose(file);
            return 0;
        }
        if (*size >= MAX_RECORDS) {
            fclose(file);
            return 0;
        }

        data[*size].id = id;
        data[*size].score = score;
        (*size)++;
    }

    fclose(file);
    return 1;
}

void showResults(const Result data[], int size) {
    if (size == 0) {
        puts("No data");
        return;
    }
    for (int i = 0; i < size; i++) {
        printf("%d %d\n", data[i].id, data[i].score);
    }
}

void printStatistics(const Result data[], int size) {
    if (size == 0) {
        puts("No data");
        return;
    }

    long long sum = 0;
    int passed = 0;
    int minIdx = 0;
    int maxIdx = 0;

    for (int i = 0; i < size; i++) {
        sum += data[i].score;
        if (data[i].score >= 60) {
            passed++;
        }
        if (data[i].score < data[minIdx].score) {
            minIdx = i;
        }
        if (data[i].score > data[maxIdx].score) {
            maxIdx = i;
        }
    }

    double average = (double)sum / size;
    printf("Count: %d\n", size);
    printf("Average: %.2f\n", average);
    printf("Passed: %d\n", passed);
    printf("Min: %d:%d\n", data[minIdx].id, data[minIdx].score);
    printf("Max: %d:%d\n", data[maxIdx].id, data[maxIdx].score);
}

int findResultById(const Result data[], int size, int id) {
    for (int i = 0; i < size; i++) {
        if (data[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printVariantRange(const Result data[], int size) {
    if (size == 0) {
        puts("No data");
        return;
    }

    int matches = 0;
    for (int i = 0; i < size; i++) {
        if (data[i].score >= 60 && data[i].score <= 80) {
            printf("%d %d\n", data[i].id, data[i].score);
            matches++;
        }
    }

    if (matches == 0) {
        puts("No matches");
    }
}

int saveResults(const char *filename, const Result data[], int size) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }

    for (int i = 0; i < size; i++) {
        if (fprintf(file, "%d %d\n", data[i].id, data[i].score) < 0) {
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        return 0;
    }
    return 1;
}

int main(void) {
    Result data[MAX_RECORDS];
    int size = 0;

    if (!loadResults("results.txt", data, &size)) {
        puts("Load error");
        return 1;
    }

    int command;
    for (;;) {
        puts("1 Show | 2 Stats | 3 Find | 4 Variant | 5 Save | 0 Exit");
        if (scanf("%d", &command) != 1) {
            puts("Input error");
            return 1;
        }

        if (command == 0) {
            break;
        } else if (command == 1) {
            showResults(data, size);
        } else if (command == 2) {
            printStatistics(data, size);
        } else if (command == 3) {
            int id;
            if (scanf("%d", &id) != 1) {
                puts("Input error");
                return 1;
            }
            int idx = findResultById(data, size, id);
            if (idx < 0) {
                puts("Not found");
            } else {
                printf("Found: %d %d\n", data[idx].id, data[idx].score);
            }
        } else if (command == 4) {
            printVariantRange(data, size);
        } else if (command == 5) {
            if (saveResults("report.txt", data, size)) {
                puts("Saved");
            } else {
                puts("Save error");
            }
        } else {
            puts("Unknown command");
        }
    }

    return 0;
}
