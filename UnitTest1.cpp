#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.1 C.c"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestProcessFile_OddSums)
        {
            // створюємо вхідний файл з контрольними числами
            const char* inFile = "test_input.txt";
            const char* outFile = "test_output.txt";

            FILE* f = fopen(inFile, "w");
            // числа: 4 7 2 3 5 6 9 8 1 10
            // непарні: 7, 3, 5, 9, 1
            // суми:   7, 10, 15, 24, 25
            fprintf(f, "4 7 2 3 5 6 9 8 1 10");
            fclose(f);

            // запускаємо твою функцію
            processFile(inFile, outFile);

            // читаємо результат
            FILE* fout = fopen(outFile, "r");
            Assert::IsNotNull(fout, L"File not created");

            int a, b, c, d, e;
            int readCount = fscanf(fout, "%d %d %d %d %d", &a, &b, &c, &d, &e);
            fclose(fout);

            // перевірка
            Assert::AreEqual(5, readCount);
            Assert::AreEqual(7, a);
            Assert::AreEqual(10, b);
            Assert::AreEqual(15, c);
            Assert::AreEqual(24, d);
            Assert::AreEqual(25, e);
        }
    };
}