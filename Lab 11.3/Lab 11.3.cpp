#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstring>
#include <Windows.h>

using namespace std;

// Перерахування спеціальностей
enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INF, HANDICRAFT };
string specNames[] = { "Comp. Science", "Informatics  ", "Math & Econ  ", "Phys & Inf   ", "Handicraft   " };

// Union для третьої оцінки (залежно від спеціальності)
union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

// Структура студента
struct Student {
    char surname[51];
    int course;
    Speciality speciality;
    int physics;
    int math;
    ThirdGrade thirdGrade;
};

// Прототипи функцій
void Create(const char* fName);
void Print(const char* fName);
void PhysicalSort(const char* fName);
void CreateIndex(const char* fName, const char* gName);
void PrintIndexed(const char* fName, const char* gName);
int BinSearch(const char* fName, const char* gName, const char* surname, int spec, int grade);
bool NeedsSwap(Student a, Student b);

int main() {
    // Налаштування кирилиці
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fName[100], gName[100] = "index.bin";
    int menu;

    cout << "Enter filename: "; cin >> fName;

    do {
        cout << "\n========= MENU =========" << endl;
        cout << "1. Add student" << endl;
        cout << "2. Print table" << endl;
        cout << "3. Physical sort (File)" << endl;
        cout << "4. Create index (File)" << endl;
        cout << "5. Print indexed table" << endl;
        cout << "6. Binary search" << endl;
        cout << "0. Exit" << endl;
        cout << "------------------------" << endl;
        cout << "Select: ";
        cin >> menu;

        switch (menu) {
        case 1: Create(fName); break;
        case 2: Print(fName); break;
        case 3: PhysicalSort(fName); Print(fName); break;
        case 4: CreateIndex(fName, gName); break;
        case 5: PrintIndexed(fName, gName); break;
        case 6: {
            char s[51]; int sp, gr;
            cout << "Enter search criteria:" << endl;
            cout << "Surname: "; cin >> s;
            cout << "Spec (0-CS, 1-INF, 2-ME, 3-PI, 4-HC): "; cin >> sp;
            cout << "Grade (3rd subject): "; cin >> gr;
            int res = BinSearch(fName, gName, s, sp, gr);
            if (res != -1) cout << "Student found at physical index: " << res << endl;
            else cout << "Student NOT found (Make sure you created index first!)" << endl;
            break;
        }
        }
    } while (menu != 0);

    return 0;
}

void Create(const char* fName) {
    ofstream f(fName, ios::binary | ios::app);
    char ch;
    do {
        Student s;
        cout << "Surname: "; cin >> s.surname;
        cout << "Course: "; cin >> s.course;
        int sp; cout << "Spec (0-4): "; cin >> sp;
        s.speciality = (Speciality)sp;
        cout << "Physics grade: "; cin >> s.physics;
        cout << "Math grade: "; cin >> s.math;
        if (s.speciality == COMPUTER_SCIENCE) { cout << "Prog grade: "; cin >> s.thirdGrade.programming; }
        else if (s.speciality == INFORMATICS) { cout << "Num. Meth grade: "; cin >> s.thirdGrade.numericalMethods; }
        else { cout << "Pedagogy grade: "; cin >> s.thirdGrade.pedagogy; }

        f.write((char*)&s, sizeof(Student));
        cout << "Add another? (y/n): "; cin >> ch;
    } while (ch == 'y');
    f.close();
}

void Print(const char* fName) {
    ifstream f(fName, ios::binary);
    if (!f) { cout << "File not found!" << endl; return; }

    Student s;
    int i = 0;
    string line = "+----+--------------+-----+---------------+----+----+------+------+------+";

    cout << "\n" << line << endl;
    cout << "|  # | Surname      | Crs | Speciality    | Ph | Mt | Prog | Num  | Ped  |" << endl;
    cout << line << endl;

    while (f.read((char*)&s, sizeof(Student))) {
        cout << "| " << setw(2) << right << ++i << " | "
            << setw(12) << left << s.surname << " | "
            << setw(3) << right << s.course << " | "
            << setw(13) << left << specNames[s.speciality] << " | "
            << setw(2) << s.physics << " | "
            << setw(2) << s.math << " | ";

        if (s.speciality == COMPUTER_SCIENCE)
            cout << setw(4) << s.thirdGrade.programming << " |      |      |";
        else if (s.speciality == INFORMATICS)
            cout << "     | " << setw(4) << s.thirdGrade.numericalMethods << " |      |";
        else
            cout << "     |      | " << setw(4) << s.thirdGrade.pedagogy << " |";
        cout << endl;
    }
    cout << line << endl;
    f.close();
}

bool NeedsSwap(Student a, Student b) {
    // 1. Сортування за спеціальністю
    if (a.speciality > b.speciality) return true;
    if (a.speciality < b.speciality) return false;

    // 2. Сортування за оцінкою з 3-го предмета (за спаданням)
    int gA = (a.speciality == COMPUTER_SCIENCE) ? a.thirdGrade.programming :
        (a.speciality == INFORMATICS ? a.thirdGrade.numericalMethods : a.thirdGrade.pedagogy);
    int gB = (b.speciality == COMPUTER_SCIENCE) ? b.thirdGrade.programming :
        (b.speciality == INFORMATICS ? b.thirdGrade.numericalMethods : b.thirdGrade.pedagogy);
    if (gA < gB) return true;
    if (gA > gB) return false;

    // 3. Сортування за прізвищем (алфавіт)
    return strcmp(a.surname, b.surname) > 0;
}

void PhysicalSort(const char* fName) {
    fstream f(fName, ios::binary | ios::in | ios::out);
    if (!f) return;
    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            Student s1, s2;
            f.seekg(j * sizeof(Student)); f.read((char*)&s1, sizeof(Student));
            f.read((char*)&s2, sizeof(Student));
            if (NeedsSwap(s1, s2)) {
                f.seekp(j * sizeof(Student));
                f.write((char*)&s2, sizeof(Student));
                f.write((char*)&s1, sizeof(Student));
            }
        }
    f.close();
    cout << "Physical sort complete." << endl;
}

void CreateIndex(const char* fName, const char* gName) {
    ifstream f(fName, ios::binary);
    if (!f) return;
    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);
    if (n <= 0) return;

    int* idx = new int[n];
    for (int i = 0; i < n; i++) idx[i] = i;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            Student s1, s2;
            f.seekg(idx[j] * sizeof(Student)); f.read((char*)&s1, sizeof(Student));
            f.seekg(idx[j + 1] * sizeof(Student)); f.read((char*)&s2, sizeof(Student));
            if (NeedsSwap(s1, s2)) swap(idx[j], idx[j + 1]);
        }

    ofstream g(gName, ios::binary);
    g.write((char*)idx, n * sizeof(int));

    delete[] idx; f.close(); g.close();
    cout << "Index file created successfully." << endl;
}

void PrintIndexed(const char* fName, const char* gName) {
    ifstream f(fName, ios::binary), g(gName, ios::binary);
    if (!g || !f) { cout << "Index or data file missing!" << endl; return; }

    g.seekg(0, ios::end);
    int n = g.tellg() / sizeof(int);
    int* idx = new int[n];
    g.seekg(0);
    g.read((char*)idx, n * sizeof(int));

    string line = "+----+--------------+-----+---------------+----+----+------+------+------+";
    cout << "\nINDEXED TABLE:" << endl;
    cout << line << endl;
    cout << "|  # | Surname      | Crs | Speciality    | Ph | Mt | Prog | Num  | Ped  |" << endl;
    cout << line << endl;

    for (int i = 0; i < n; i++) {
        Student s;
        f.seekg(idx[i] * sizeof(Student));
        f.read((char*)&s, sizeof(Student));

        cout << "| " << setw(2) << right << i + 1 << " | "
            << setw(12) << left << s.surname << " | "
            << setw(3) << right << s.course << " | "
            << setw(13) << left << specNames[s.speciality] << " | "
            << setw(2) << s.physics << " | "
            << setw(2) << s.math << " | ";

        if (s.speciality == COMPUTER_SCIENCE)
            cout << setw(4) << s.thirdGrade.programming << " |      |      |";
        else if (s.speciality == INFORMATICS)
            cout << "     | " << setw(4) << s.thirdGrade.numericalMethods << " |      |";
        else
            cout << "     |      | " << setw(4) << s.thirdGrade.pedagogy << " |";
        cout << endl;
    }
    cout << line << endl;
    delete[] idx; f.close(); g.close();
}

int BinSearch(const char* fName, const char* gName, const char* surname, int spec, int grade) {
    ifstream f(fName, ios::binary), g(gName, ios::binary);
    if (!g || !f) return -1;

    g.seekg(0, ios::end);
    int n = g.tellg() / sizeof(int);
    if (n <= 0) return -1;

    int* idx = new int[n];
    g.seekg(0);
    g.read((char*)idx, n * sizeof(int));

    int L = 0, R = n - 1, m;
    int foundIdx = -1;

    while (L <= R) {
        m = L + (R - L) / 2;
        Student s;
        f.seekg(idx[m] * sizeof(Student));
        f.read((char*)&s, sizeof(Student));

        int sG = (s.speciality == COMPUTER_SCIENCE) ? s.thirdGrade.programming :
            (s.speciality == INFORMATICS ? s.thirdGrade.numericalMethods : s.thirdGrade.pedagogy);

        // Перевірка на збіг
        if (strcmp(s.surname, surname) == 0 && (int)s.speciality == spec && sG == grade) {
            foundIdx = idx[m];
            break;
        }

        // Логіка руху (має збігатися з порядком сортування)
        if ((int)s.speciality < spec ||
            ((int)s.speciality == spec && sG > grade) ||
            ((int)s.speciality == spec && sG == grade && strcmp(s.surname, surname) < 0))
        {
            L = m + 1;
        }
        else {
            R = m - 1;
        }
    }

    delete[] idx; f.close(); g.close();
    return foundIdx;
}