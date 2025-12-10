#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// --- Функція для формування файлу з випадковими числами ---
void createFile(const char* filename, int count) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Cannot open file %s\n", filename);
        return;
    }
    for (int i = 0; i < count; i++) {
        int num = rand() % 100; // випадкові числа від 0 до 99
        fprintf(f, "%d ", num);
    }
    fclose(f);
}

// --- Функція для запису сум непарних компонент в інший файл ---
void processFile(const char* inputFile, const char* outputFile) {
    FILE* fin = fopen(inputFile, "r");
    FILE* fout = fopen(outputFile, "w");
    if (!fin || !fout) {
        printf("Cannot open file.\n");
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        return;
    }

    int num;
    int sum = 0;
    int oddCount = 0;

    while (fscanf(fin, "%d", &num) == 1) {
        if (num % 2 != 0) { // якщо число непарне
            sum += num;
            oddCount++;
            fprintf(fout, "%d ", sum);
        }
    }

    fclose(fin);
    fclose(fout);
}

void printFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Cannot open file %s\n", filename);
        return;
    }
    int num;
    while (fscanf(f, "%d", &num) == 1) {
        printf("%d ", num);
    }
    printf("\n");
    fclose(f);
}

void printInputFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return;
    int num;
    printf("Input file contents:\n");
    while (fscanf(f, "%d", &num) == 1) {
        printf("%d ", num);
    }
    printf("\n");
    fclose(f);
}

int main() {
    char inputName[100], outputName[100];
    int count;

    printf("Enter input filename: ");
    scanf("%s", inputName);
    printf("Enter number of integers to generate: ");
    scanf("%d", &count);
    printf("Enter output filename: ");
    scanf("%s", outputName);

    createFile(inputName, count);
    printInputFile(inputName);   // виводимо всі числа
    processFile(inputName, outputName);
    printf("Resulting file contents:\n");
    printFile(outputName);       // виводимо суми непарних

    return 0;
}