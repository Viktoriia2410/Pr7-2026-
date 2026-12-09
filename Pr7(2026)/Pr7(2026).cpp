
#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <algorithm>
#include <fcntl.h>
#include <io.h>

using namespace std;

// Перевірка, чи всі цифри числа різні
bool differentDigits(int number)
{
    bool digits[10] = { false };

    while (number > 0)
    {
        int digit = number % 10;

        if (digits[digit])
            return false;

        digits[digit] = true;
        number /= 10;
    }

    return true;
}

// Структура студента
struct Student
{
    wstring surname;
    double mark;
};

// Структура замовлення
struct Order
{
    int table;
    int dishes;
};

// ЗАВДАННЯ 1
void task1()
{
    queue<int> numbers;
    vector<int> values;

    wcout << L"\nЗАВДАННЯ 1. ОПРАЦЮВАННЯ ЧИСЕЛ\n";

    wcout << L"Введіть 18 цілих чисел:\n";

    for (int i = 0; i < 18; i++)
    {
        int x;
        wcout << L"Число " << i + 1 << L": ";
        wcin >> x;

        numbers.push(x);
    }

    while (!numbers.empty())
    {
        values.push_back(numbers.front());
        numbers.pop();
    }

    int minPos = 0;
    int maxPos = 0;

    for (int i = 1; i < 18; i++)
    {
        if (values[i] < values[minPos])
            minPos = i;

        if (values[i] > values[maxPos])
            maxPos = i;
    }

    int sum = 0;

    int start = min(minPos, maxPos);
    int finish = max(minPos, maxPos);

    for (int i = start + 1; i < finish; i++)
    {
        sum += values[i];
    }

    wcout << L"\nМінімальний елемент: " << values[minPos];
    wcout << L"\nМаксимальний елемент: " << values[maxPos];
    wcout << L"\nСума елементів між ними: " << sum << L"\n";
}

// ЗАВДАННЯ 2
void task2()
{
    queue<int> source;
    queue<int> result;

    wcout << L"\nЗАВДАННЯ 2. ФІЛЬТРУВАННЯ ЕЛЕМЕНТІВ\n";

    for (int i = 1; i <= 200; i++)
    {
        source.push(i);
    }

    while (!source.empty())
    {
        int x = source.front();
        source.pop();

        if (differentDigits(x))
        {
            result.push(x);
        }
    }

    wcout << L"Числа, у яких усі цифри різні:\n";

    while (!result.empty())
    {
        wcout << result.front() << L" ";
        result.pop();
    }

    wcout << L"\n";
}

// ЗАВДАННЯ 3
void task3()
{
    queue<wchar_t> letters;

    wstring text;

    wcout << L"\nЗАВДАННЯ 3. ОПРАЦЮВАННЯ СИМВОЛІВ\n";

    wcout << L"Введіть рядок: ";
    getline(wcin >> ws, text);

    for (int i = 0; i < text.length(); i++)
    {
        letters.push(text[i]);
    }

    vector<wchar_t> symbols;

    while (!letters.empty())
    {
        symbols.push_back(letters.front());
        letters.pop();
    }

    int count = 0;

    for (int i = 0; i < symbols.size() - 1; i++)
    {
        if (symbols[i] == symbols[i + 1])
        {
            count++;
        }
    }

    wcout << L"Кількість пар однакових сусідніх символів: "
        << count << L"\n";
}

// ЗАВДАННЯ 4
void task4()
{
    queue<Student> students;

    int n;

    wcout << L"\nЗАВДАННЯ 4. ОПРАЦЮВАННЯ ЗАПИСІВ\n";

    wcout << L"Введіть кількість студентів: ";
    wcin >> n;

    for (int i = 0; i < n; i++)
    {
        Student s;

        wcout << L"\nПрізвище студента: ";
        wcin >> s.surname;

        wcout << L"Середній бал: ";
        wcin >> s.mark;

        students.push(s);
    }

    double maxMark = 0;

    queue<Student> copy = students;

    while (!copy.empty())
    {
        if (copy.front().mark > maxMark)
        {
            maxMark = copy.front().mark;
        }

        copy.pop();
    }

    wcout << L"\nНайвищий середній бал: " << maxMark;
    wcout << L"\nСтуденти з таким результатом:\n";

    while (!students.empty())
    {
        Student s = students.front();
        students.pop();

        if (s.mark == maxMark)
        {
            wcout << s.surname << L" - " << s.mark << L"\n";
        }
    }
}

// ЗАВДАННЯ 5
void task5()
{
    queue<Order> orders;

    int n;

    wcout << L"\nЗАВДАННЯ 5. МОДЕЛЮВАННЯ ПРОЦЕСУ\n";

    wcout << L"Введіть кількість замовлень: ";
    wcin >> n;

    for (int i = 0; i < n; i++)
    {
        Order order;

        wcout << L"\nЗамовлення " << i + 1 << L"\n";

        wcout << L"Номер столика: ";
        wcin >> order.table;

        wcout << L"Кількість страв: ";
        wcin >> order.dishes;

        orders.push(order);
    }

    int totalDishes = 0;

    wcout << L"\nОБРОБКА ЗАМОВЛЕНЬ:\n";

    while (!orders.empty())
    {
        Order order = orders.front();
        orders.pop();

        wcout << L"Столик №" << order.table
            << L", кількість страв: " << order.dishes << L"\n";

        totalDishes += order.dishes;
    }

    wcout << L"\nЗагальна кількість страв: "
        << totalDishes << L"\n";
}

// ГОЛОВНА ФУНКЦІЯ
int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    int choice;

    do
    {
        wcout << L"\n====================================\n";
        wcout << L"       ПРАКТИЧНА РОБОТА №7\n";
        wcout << L"          РЕАЛІЗАЦІЯ ЧЕРГИ\n";
        wcout << L"====================================\n";

        wcout << L"1. Опрацювання чисел\n";
        wcout << L"2. Фільтрування елементів\n";
        wcout << L"3. Опрацювання символів\n";
        wcout << L"4. Опрацювання записів\n";
        wcout << L"5. Моделювання процесу\n";
        wcout << L"0. Вихід\n";

        wcout << L"\nОберіть завдання: ";
        wcin >> choice;

        switch (choice)
        {
        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 3:
            task3();
            break;

        case 4:
            task4();
            break;

        case 5:
            task5();
            break;

        case 0:
            wcout << L"\nРоботу завершено!\n";
            break;

        default:
            wcout << L"\nНеправильний вибір! Спробуйте ще раз.\n";
        }

    } while (choice != 0);

    return 0;
}