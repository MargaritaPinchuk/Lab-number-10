#include <iostream>
#include <iomanip>
#include <clocale>
#include "Rational.h"

using std::cout;
using std::cin;

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ДЕМОНСТРАЦИЯ КЛАССА Rational ДЛЯ РАБОТЫ С ДРОБЯМИ\n";
    cout << "Класс реализует обыкновенные дроби в канонической форме\n" << '\n';

    try {
        // 1. ТЕСТИРОВАНИЕ КОНСТРУКТОРОВ 
        cout << "1. ТЕСТИРОВАНИЕ КОНСТРУКТОРОВ И НОРМАЛИЗАЦИИ\n";

        Rational r1;                   // Дробь по умолчанию 0/1
        Rational r2(3, 4);             // Положительная дробь
        Rational r3(-2, 3);            // Отрицательная дробь
        Rational r4(4, 8);             // Дробь для сокращения (4/8 = 1/2)
        Rational r5(6);                // Целое число

        cout << "Rational() - дробь по умолчанию: " << r1.getInfo() << '\n';
        cout << "Rational(3, 4) - обычная дробь: " << r2.getInfo() << '\n';
        cout << "Rational(-2, 3) - отрицательная дробь: " << r3.getInfo() << '\n';
        cout << "Rational(4, 8) - автосокращение: " << r4.getInfo() << '\n';
        cout << "Rational(6) - целое число: " << r5.getInfo() << '\n';

        // 2. ТЕСТИРОВАНИЕ АРИФМЕТИЧЕСКИХ ОПЕРАЦИЙ 
        cout << "\n2. ТЕСТИРОВАНИЕ АРИФМЕТИЧЕСКИХ ОПЕРАЦИЙ\n";

        Rational a(1, 2);
        Rational b(1, 3);
        Rational c(2, 5);

        cout << "a = 1/2: " << a.getInfo() << '\n';
        cout << "b = 1/3: " << b.getInfo() << '\n';
        cout << "c = 2/5: " << c.getInfo() << '\n';

        cout << "a + b (1/2 + 1/3): " << (a + b).getInfo() << '\n';
        cout << "a - b (1/2 - 1/3): " << (a - b).getInfo() << '\n';
        cout << "a * b (1/2 * 1/3): " << (a * b).getInfo() << '\n';
        cout << "a / b (1/2 ÷ 1/3): " << (a / b).getInfo() << '\n';
        cout << "a + b + c (цепочка): " << (a + b + c).getInfo() << '\n';

        // 3. ТЕСТИРОВАНИЕ УНАРНЫХ ОПЕРАТОРОВ 
        cout << "\n3. ТЕСТИРОВАНИЕ УНАРНЫХ ОПЕРАТОРОВ\n";

        Rational d(3, 5);
        Rational e(-4, 7);

        cout << "d = 3/5: " << d.getInfo() << '\n';
        cout << "-d (унарный минус): " << (-d).getInfo() << '\n';
        cout << "!d (обратная дробь): " << (!d).getInfo() << '\n';
        cout << "e = -4/7: " << e.getInfo() << '\n';
        cout << "-e (унарный минус): " << (-e).getInfo() << '\n';
        cout << "!e (обратная дробь): " << (!e).getInfo() << '\n';

        // 4. ТЕСТИРОВАНИЕ ОПЕРАТОРОВ СРАВНЕНИЯ 
        cout << "\n4. ТЕСТИРОВАНИЕ ОПЕРАТОРОВ СРАВНЕНИЯ\n";

        Rational x(1, 2);
        Rational y(2, 4);  // Эквивалентно 1/2
        Rational z(1, 3);
        Rational w(3, 4);

        cout << "x = 1/2, y = 2/4, z = 1/3, w = 3/4\n" << '\n';
 
        cout << "x == y (1/2 == 2/4): " << (x == y) << '\n';
        cout << "x != z (1/2 != 1/3): " << (x != z) << '\n';
        cout << "z < x (1/3 < 1/2): " << (z < x) << '\n';
        cout << "x > z (1/2 > 1/3): " << (x > z) << '\n';
        cout << "x <= y (1/2 <= 2/4): " << (x <= y) << '\n';
        cout << "w >= x (3/4 >= 1/2): " << (w >= x) << '\n';

        // 5. ТЕСТИРОВАНИЕ ИНКРЕМЕНТА И ДЕКРЕМЕНТА 
        cout << "\n5. ТЕСТИРОВАНИЕ ИНКРЕМЕНТА И ДЕКРЕМЕНТА\n";

        Rational inc(2, 3);
        Rational dec(5, 4);

        cout << "Дробь inc = " << inc.getInfo() << '\n';
        cout << "++inc = " << (++inc).getInfo() << '\n';
        cout << "inc++ = " << (inc++).getInfo() << '\n';
        cout << "После inc++: inc = " << inc.getInfo() << '\n';

        cout << "\nДробь dec = " << dec.getInfo() << '\n';
        cout << "--dec = " << (--dec).getInfo() << '\n';
        cout << "dec-- = " << (dec--).getInfo() << '\n';
        cout << "После dec--: dec = " << dec.getInfo() << '\n';

        // 6. ТЕСТИРОВАНИЕ СОСТАВНЫХ ОПЕРАТОРОВ ПРИСВАИВАНИЯ 
        cout << "\n6. ТЕСТИРОВАНИЕ СОСТАВНЫХ ОПЕРАТОРОВ ПРИСВАИВАНИЯ\n";

        Rational result(1, 2);

        cout << "Исходное значение result = " << result.getInfo() << '\n';
        result += Rational(1, 4);
        cout << "После result += 1/4: result = " << result.getInfo() << '\n';
        result -= Rational(1, 8);
        cout << "После result -= 1/8: result = " << result.getInfo() << '\n';
        result *= Rational(2, 1);
        cout << "После result *= 2: result = " << result.getInfo() << '\n';
        result /= Rational(3, 2);
        cout << "После result /= 3/2: result = " << result.getInfo() << '\n';

        // 7. ТЕСТИРОВАНИЕ ПРИВЕДЕНИЯ ТИПОВ 
        cout << "\n7. ТЕСТИРОВАНИЕ ПРИВЕДЕНИЯ ТИПОВ\n";

        Rational d1(3, 4);
        Rational d2(5, 3);

        cout << "d1 = 3/4: " << d1.getInfo() << '\n';
        cout << "static_cast<double>(d1): " << static_cast<double>(d1) << '\n';
        cout << "static_cast<float>(d1): " << static_cast<float>(d1) << '\n';

        cout << "\nd2 = 5/3: " << d2.getInfo() << '\n';
        cout << "static_cast<double>(d2): " << static_cast<double>(d2) << '\n';
        cout << "static_cast<float>(d2): " << static_cast<float>(d2) << '\n';

        // 8. ТЕСТИРОВАНИЕ ВВОДА/ВЫВОДА 
        cout << "\n8. ТЕСТИРОВАНИЕ ВВОДА/ВЫВОДА\n";

        Rational input1(7, 8);
        Rational input2(-3, 5);
        Rational input3(4, 1);

        cout << "Тест вывода оператором <<:\n";
        cout << "  input1: " << input1 << '\n';
        cout << "  input2: " << input2 << '\n';
        cout << "  input3: " << input3 << '\n';

        // 9. ТЕСТИРОВАНИЕ ОБРАБОТКИ ОШИБОК (ИСКЛЮЧЕНИЙ)
        cout << "\n9. ТЕСТИРОВАНИЕ ОБРАБОТКИ ОШИБОК (ИСКЛЮЧЕНИЙ)\n";

        try {
            Rational zero(0, 1);
            Rational div_error = a / zero;
            cout << "ОШИБКА: Исключение не было выброшено!\n";
        }
        catch (const RationalException& e) {
            cout << "Деление на ноль: a / 0: Поймано исключение: " << e.what() << '\n';
        }

        try {
            Rational zero(0, 1);
            Rational recip_error = !zero;
            cout << "ОШИБКА: Исключение не было выброшено!\n";
        }
        catch (const RationalException& e) {
            cout << "Обратная к нулю: !0: Поймано исключение: " << e.what() << '\n';
        }

        // 10. ПРАКТИЧЕСКИЙ ПРИМЕР: ВЫЧИСЛЕНИЕ СУММЫ РЯДА
        cout << "\n10. ПРАКТИЧЕСКИЙ ПРИМЕР: ВЫЧИСЛЕНИЕ СУММЫ РЯДА\n";

        Rational series_sum;
        cout << "Вычисление суммы ряда: 1/1 + 1/2 + 1/3 + ... + 1/10\n";

        for (int i = 1; i <= 10; ++i) {
            series_sum += Rational(1, static_cast<uint32_t>(i));
        }

        cout << "Результат в виде дроби: " << series_sum.getInfo() << '\n';
        cout << "В десятичном виде: " << static_cast<double>(series_sum) << '\n';

       
    }
    catch (const RationalException& e) {
        cout << "\nОШИБКА RationalException: " << e.what() << '\n';
        return 1;
    }
    catch (const std::exception& e) {
        cout << "\nНЕИЗВЕСТНАЯ ОШИБКА: " << e.what() << '\n';
        return 1;
    }
    cout << "\nТЕСТИРОВАНИЕ ЗАВЕРШЕНО УСПЕШНО!\n";


    return 0;
}