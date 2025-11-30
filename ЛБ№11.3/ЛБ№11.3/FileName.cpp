#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <Windows.h>
using namespace std;

struct Zodiac
{
    string prizv;
    string name;
    string sign;
    int birthday[3];
};

void AddRecord(const string& fname);
void Print(const string& fname);
void FindBySign(const string& fname, const string& sign);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string fname;
    cout << "Введіть ім'я файлу: ";
    getline(cin, fname);

    int menuItem;
    do {
        cout << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - додати одну людину у файл" << endl;
        cout << " [2] - вивід списку з файлу" << endl;
        cout << " [3] - пошук людей за знаком Зодіаку" << endl;
        cout << " [0] - вихід" << endl << endl;

        cout << "Введіть значення: ";
        cin >> menuItem;
        cin.ignore();

        switch (menuItem)
        {
        case 1:
            AddRecord(fname);
            break;

        case 2:
            Print(fname);
            break;

        case 3:
        {
            cout << "Введіть знак Зодіаку: ";
            string s;
            getline(cin, s);

            FindBySign(fname, s);
            break;
        }

        case 0:
            break;

        default:
            cout << "Помилка! Введіть існуючий пункт меню." << endl;
        }

    } while (menuItem != 0);

    return 0;
}

void AddRecord(const string& fname)
{
    ofstream fout(fname, ios::app);

    if (!fout)
    {
        cout << "Помилка відкриття файлу!" << endl;
        return;
    }

    Zodiac z;

    cout << " прізвище: ";
    getline(cin, z.prizv);

    cout << " ім'я: ";
    getline(cin, z.name);

    cout << " знак Зодіаку: ";
    getline(cin, z.sign);

    cout << " день народження (день місяць рік): ";
    cin >> z.birthday[0] >> z.birthday[1] >> z.birthday[2];
    cin.ignore();

    fout << z.prizv << ";" << z.name << ";" << z.sign << ";"
        << z.birthday[0] << " " << z.birthday[1] << " " << z.birthday[2] << endl;

    cout << "Додано!" << endl;
}

void Print(const string& fname)
{
    ifstream fin(fname);

    if (!fin)
    {
        cout << "Файл не знайдено!" << endl;
        return;
    }

    cout << "==================================================================================" << endl;
    cout << "| № | Прізвище      | Ім’я           | Знак Зодіаку      |   День народження     |" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;

    string line;
    int index = 1;

    while (getline(fin, line))
    {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);

        if (p1 == string::npos || p2 == string::npos || p3 == string::npos)
            continue;

        Zodiac z;
        z.prizv = line.substr(0, p1);
        z.name = line.substr(p1 + 1, p2 - p1 - 1);
        z.sign = line.substr(p3 + 1, line.size() - p3 - 1);

        string dateStr = line.substr(p3 + 1);
        sscanf_s(dateStr.c_str(), "%d %d %d", &z.birthday[0], &z.birthday[1], &z.birthday[2]);

        cout << "| " << setw(3) << right << index << " ";
        cout << "| " << setw(14) << left << z.prizv;
        cout << "| " << setw(14) << left << z.name;
        cout << "| " << setw(17) << left << z.sign;

        cout << "|  " << setw(2) << setfill('0') << z.birthday[0] << "."
            << setw(2) << z.birthday[1] << "."
            << setw(4) << setfill(' ') << z.birthday[2] << "     |" << endl;

        index++;
    }

    cout << "==================================================================================" << endl;
}

void FindBySign(const string& fname, const string& sign)
{
    ifstream fin(fname);

    if (!fin)
    {
        cout << "Файл не знайдено!" << endl;
        return;
    }

    cout << "Люди зі знаком \"" << sign << "\":" << endl << endl;

    string line;
    bool found = false;

    while (getline(fin, line))
    {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos)
            continue;

        string signFile = line.substr(p2 + 1, p3 - p2 - 1);

        if (signFile == sign)
        {
            string prizv = line.substr(0, p1);
            string name = line.substr(p1 + 1, p2 - p1 - 1);

            int d, m, y;
            sscanf_s(line.substr(p3 + 1).c_str(), "%d %d %d", &d, &m, &y);

            cout << prizv << " " << name << ", "
                << d << "." << m << "." << y << endl;

            found = true;
        }
    }

    if (!found)
        cout << "Немає людей з таким знаком Зодіаку." << endl;
}
