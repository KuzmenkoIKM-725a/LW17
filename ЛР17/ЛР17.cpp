#include <iostream>
#include <windows.h>

using namespace std;

class Time 
{
    protected:
    int hours;
    int minutes;
    int seconds;

    public:
 
    Time(int h = 0, int m = 0, int s = 0) 
    {
        setTime(h, m, s);
    }


    void setTime(int h, int m, int s) 
    {
        setHour(h);
        setMinute(m);
        setSecond(s);
    }

    void setHour(int h) 
    {
        if (h >= 0 && h < 24) 
        {
            hours = h;
        }
        else 
        {
            cout << "Помилка: Недопустиме значення годин (" << h << ")! Встановлено 0." << endl;
            hours = 0;
        }
    }

    void setMinute(int m) 
    {
        if (m >= 0 && m < 60) 
        {
            minutes = m;
        }
        else 
        {
            cout << "Помилка: Недопустиме значення хвилин (" << m << ")! Встановлено 0." << endl;
            minutes = 0;
        }
    }

    void setSecond(int s) 
    {
        if (s >= 0 && s < 60) 
        {
            seconds = s;
        }
        else 
        {
            cout << "Помилка: Недопустиме значення секунд (" << s << ")! Встановлено 0." << endl;
            seconds = 0;
        }
    }

    void printTime() 
    {
        cout << "Поточний час: " << hours << " год " << minutes << " хв " << seconds << " сек" << endl;
    }
};

class AdvancedTime : public Time 
{
    public:
    AdvancedTime(int h = 0, int m = 0, int s = 0) : Time(h, m, s) {}

    void addSeconds(int s) 
    {
        long totalSeconds = hours * 3600 + minutes * 60 + seconds + s;

        totalSeconds = (totalSeconds % 86400 + 86400) % 86400;

        hours = totalSeconds / 3600;
        minutes = (totalSeconds % 3600) / 60;
        seconds = totalSeconds % 60;
    }

    void addMinutes(int m) 
    {
        addSeconds(m * 60);
    }

    void addHours(int h) 
    {
        addSeconds(h * 3600);
    }
};

int main() 
{
    setlocale(LC_ALL, "ukr");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Демонстрація Базового Класу Time ===" << endl;
    Time baseTime(10, 30, 45);
    baseTime.printTime();

    cout << "\nЗміна окремих полів (перевірка валідації):" << endl;
    baseTime.setHour(25);
    baseTime.setHour(14);
    baseTime.setMinute(-5);
    baseTime.setMinute(15);
    baseTime.printTime();


    cout << "\n=== Демонстрація Дочірнього Класу AdvancedTime ===" << endl;
    AdvancedTime advTime(23, 59, 50);
    advTime.printTime();

    cout << "\nДодаємо 15 секунд (повинен бути перехід на наступну добу):" << endl;
    advTime.addSeconds(15);
    advTime.printTime();

    cout << "\nДодаємо 2 години та 10 хвилин:" << endl;
    advTime.addHours(2);
    advTime.addMinutes(10);
    advTime.printTime();

    cout << "\nВіднімаємо 3 години (перевірка від'ємних значень):" << endl;
    advTime.addHours(-3);
    advTime.printTime();

}