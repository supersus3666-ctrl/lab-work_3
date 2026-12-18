#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Вспомогательные функции: UTF-8 <-> коды символов, классификация
vector<unsigned int> decode(const string& s)
{
    vector<unsigned int> res;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = s[i];
        unsigned int cp; int len;
        if (c < 0x80)      { cp = c;        len = 1; }
        else if (c < 0xE0) { cp = c & 0x1F; len = 2; }
        else if (c < 0xF0) { cp = c & 0x0F; len = 3; }
        else               { cp = c & 0x07; len = 4; }
        for (int k = 1; k < len && i + k < s.size(); k++)
            cp = (cp << 6) | (s[i + k] & 0x3F);
        res.push_back(cp);
        i += len;
    }
    return res;
}

bool isDigit(unsigned int c)  { return c >= '0' && c <= '9'; }

bool isLetter(unsigned int c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= 0x0410 && c <= 0x044F)
        || c == 0x0401 || c == 0x0451;
}

bool isSpace(unsigned int c)  { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == 0xA0; }


unsigned int toLower(unsigned int c)
{
    if (c >= 'A' && c <= 'Z') return c + 32;
    if (c >= 0x0410 && c <= 0x042F) return c + 32;
    if (c == 0x0401) return 0x0451;
    return c;
}

// Задание 1. Заменить в строке все пробелы на табуляции
string spacesToTabs(string s)
{
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == ' ')
            s[i] = '\t';
    return s;
}

// Задание 2. Количество букв, цифр и остальных символов
void countSymbols(const string& s, int& letters, int& digits, int& others)
{
    letters = digits = others = 0;
    vector<unsigned int> cps = decode(s);
    for (size_t i = 0; i < cps.size(); i++) {
        if (isLetter(cps[i]))      letters++;
        else if (isDigit(cps[i]))  digits++;
        else                       others++;
    }
}


// Задание 3. Количество слов в предложении
int countWords(const string& s)
{
    vector<unsigned int> cps = decode(s);
    int words = 0;
    bool inToken = false, hasLetterOrDigit = false;
    for (size_t i = 0; i <= cps.size(); i++) {
        bool space = (i == cps.size()) || isSpace(cps[i]);
        if (!space) {
            inToken = true;
            if (isLetter(cps[i]) || isDigit(cps[i])) hasLetterOrDigit = true;
        } else if (inToken) {
            if (hasLetterOrDigit) words++;
            inToken = false;
            hasLetterOrDigit = false;
        }
    }
    return words;
}

// Задание 4. Проверка, является ли строка палиндромом
bool isPalindrome(const string& s)
{
    vector<unsigned int> chars;
    vector<unsigned int> cps = decode(s);
    for (size_t i = 0; i < cps.size(); i++)
        if (isLetter(cps[i]) || isDigit(cps[i]))
            chars.push_back(toLower(cps[i]));

    if (chars.empty()) return false;
    size_t i = 0, j = chars.size() - 1;
    while (i < j) {
        if (chars[i] != chars[j]) return false;
        i++; j--;
    }
    return true;
}

// Главная программа
int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    int choice;
    do {
        cout << "\n=== Строки. Самостоятельная работа 2 ===" << endl;
        cout << "1 - Заменить пробелы на табуляции" << endl;
        cout << "2 - Количество букв, цифр и других символов" << endl;
        cout << "3 - Количество слов в предложении" << endl;
        cout << "4 - Проверка на палиндром" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        cin.ignore(10000, '\n');
        if (choice < 1 || choice > 4) {
            if (choice != 0) cout << "Нет такого пункта." << endl;
            continue;
        }

        string s;
        cout << "Введите строку: ";
        getline(cin, s);

        switch (choice) {
        case 1:
            cout << "Результат (пробелы заменены на табуляции):" << endl
                 << spacesToTabs(s) << endl;
            break;
        case 2: {
            int l, d, o;
            countSymbols(s, l, d, o);
            cout << "Букв: " << l << endl;
            cout << "Цифр: " << d << endl;
            cout << "Остальных символов: " << o << endl;
            break;
        }
        case 3:
            cout << "Количество слов: " << countWords(s) << endl;
            break;
        case 4:
            cout << (isPalindrome(s) ? "Строка является палиндромом."
                                     : "Строка не является палиндромом.") << endl;
            break;
        }
    } while (choice != 0);

    cout << "Выход." << endl;
    return 0;
}
