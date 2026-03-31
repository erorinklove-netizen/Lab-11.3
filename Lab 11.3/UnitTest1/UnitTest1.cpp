#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
// Вкажи правильний шлях до свого файлу 11.3
#include "D:\education\Lab 11.3\Lab 11.3.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        // Тест 1: Перевірка логіки порівняння прізвищ
        TEST_METHOD(TestNeedsSwapSurname)
        {
            Student s1, s2;
            s1.speciality = COMPUTER_SCIENCE;
            s2.speciality = COMPUTER_SCIENCE;
            s1.thirdGrade.programming = 5;
            s2.thirdGrade.programming = 5;

            strcpy_s(s1.surname, "Zaitsev");
            strcpy_s(s2.surname, "Abramov");

            // Оскільки прізвища сортуються за алфавітом, 
            // "Zaitsev" має бути після "Abramov", тому потрібна перестановка
            bool result = NeedsSwap(s1, s2);
            Assert::IsTrue(result);
        }

        // Тест 2: Перевірка пріоритету спеціальностей
        TEST_METHOD(TestNeedsSwapSpeciality)
        {
            Student s1, s2;
            s1.speciality = INFORMATICS; // 1
            s2.speciality = COMPUTER_SCIENCE; // 0

            // Спеціальність з більшим номером має йти пізніше
            bool result = NeedsSwap(s1, s2);
            Assert::IsTrue(result);
        }

        // Тест 3: Перевірка бінарного пошуку (робота з файлом)
        TEST_METHOD(TestBinarySearch)
        {
            const char* fName = "test_students.dat";
            const char* gName = "test_index.bin";

            // 1. Готуємо дані
            std::ofstream f(fName, std::ios::binary | std::ios::trunc);
            Student s;
            strcpy_s(s.surname, "Petrov");
            s.speciality = COMPUTER_SCIENCE;
            s.thirdGrade.programming = 5;
            s.course = 1;
            s.physics = 5;
            s.math = 5;
            f.write((char*)&s, sizeof(Student));
            f.close();

            // 2. Створюємо індекс (викликаємо твою функцію з коду)
            CreateIndex(fName, gName);

            // 3. Шукаємо студента
            int foundIndex = BinSearch(fName, gName, "Petrov", 0, 5);

            // 4. Перевірка: має повернути 0 (перший запис у файлі)
            Assert::AreEqual(0, foundIndex);

            // Очищення
            remove(fName);
            remove(gName);
        }
    };
}