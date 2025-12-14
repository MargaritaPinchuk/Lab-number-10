#include "Rational.h"
#include <sstream>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <algorithm>

using std::string;
using std::ostream;
using std::istream;

// Вспомогательные методы 

// Нахождение (НОД) алгоритмом Евклида
int32_t Rational::gcd(int32_t a, int32_t b) const {
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        int32_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Сокращение дроби
void Rational::reduce() {
    if (numerator == 0) {
        denominator = 1;
        return;
    }

    int32_t divisor = gcd(numerator, static_cast<int32_t>(denominator));
    if (divisor != 1) {
        numerator /= divisor;
        denominator /= static_cast<uint32_t>(divisor);
    }
}

// Приведение дроби к канонической форме
void Rational::normalize() {
    if (denominator == 0) {
        throw RationalException("Знаменатель должен быть не нулем!");
    }

    reduce();  // Сокращаем дробь
}

// Конструкторы 

// Конструктор по умолчанию
Rational::Rational() : numerator(0), denominator(1) {}

// Конструктор из целого числа
Rational::Rational(int32_t num) : numerator(num), denominator(1) {
    normalize();
}

// Конструктор из числителя и знаменателя
Rational::Rational(int32_t num, uint32_t den) : numerator(num), denominator(den) {
    normalize();
}

// Копирующий конструктор
Rational::Rational(const Rational& other)
    : numerator(other.numerator), denominator(other.denominator) {
}

// Оператор присваивания 

// Копирующее присваивание
Rational& Rational::operator=(const Rational& other) {
    if (this != &other) {
        numerator = other.numerator;
        denominator = other.denominator;
    }
    return *this;
}

// Арифметические операторы 

// Сложение дробей
Rational Rational::operator+(const Rational& other) const {
    // Приведение к общему знаменателю
    int64_t num1 = static_cast<int64_t>(numerator) * other.denominator;
    int64_t num2 = static_cast<int64_t>(other.numerator) * denominator;
    uint64_t common_den = static_cast<uint64_t>(denominator) * other.denominator;

    int64_t result_num = num1 + num2;

    // Проверка на переполнение при приведении к int32_t
    if (result_num > std::numeric_limits<int32_t>::max() ||
        result_num < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при сложении!");
    }

    if (common_den > std::numeric_limits<uint32_t>::max()) {
        throw RationalException("Переполнение знаменателя!");
    }

    return Rational(static_cast<int32_t>(result_num), static_cast<uint32_t>(common_den));
}

// Вычитание дробей
Rational Rational::operator-(const Rational& other) const {
    // Приведение к общему знаменателю
    int64_t num1 = static_cast<int64_t>(numerator) * other.denominator;
    int64_t num2 = static_cast<int64_t>(other.numerator) * denominator;
    uint64_t common_den = static_cast<uint64_t>(denominator) * other.denominator;

    int64_t result_num = num1 - num2;

    // Проверка на переполнение
    if (result_num > std::numeric_limits<int32_t>::max() ||
        result_num < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при вычитании!");
    }

    if (common_den > std::numeric_limits<uint32_t>::max()) {
        throw RationalException("Переполнение знаменателя!");
    }

    return Rational(static_cast<int32_t>(result_num), static_cast<uint32_t>(common_den));
}

// Умножение дробей
Rational Rational::operator*(const Rational& other) const {
    // Перемножаем числители и знаменатели
    int64_t result_num = static_cast<int64_t>(numerator) * other.numerator;
    uint64_t result_den = static_cast<uint64_t>(denominator) * other.denominator;

    // Проверка на переполнение
    if (result_num > std::numeric_limits<int32_t>::max() ||
        result_num < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при умножении!");
    }

    if (result_den > std::numeric_limits<uint32_t>::max()) {
        throw RationalException("Переполнение знаменателя!");
    }

    return Rational(static_cast<int32_t>(result_num), static_cast<uint32_t>(result_den));
}

// Деление дробей
Rational Rational::operator/(const Rational& other) const {
    // Проверка деления на ноль
    if (other.numerator == 0) {
        throw RationalException("Деление на ноль!");
    }

    // Делим путем умножения на обратную дробь
    int64_t result_num = static_cast<int64_t>(numerator) * other.denominator;
    int64_t result_den = static_cast<int64_t>(denominator) * other.numerator;

    // Обеспечиваем, чтобы знаменатель был положительным
    if (result_den < 0) {
        result_num = -result_num;
        result_den = -result_den;
    }

    // Проверка на переполнение
    if (result_num > std::numeric_limits<int32_t>::max() ||
        result_num < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при делении!");
    }

    if (result_den < 0 || static_cast<uint64_t>(result_den) > std::numeric_limits<uint32_t>::max()) {
        throw RationalException("Переполнение знаменателя!");
    }

    return Rational(static_cast<int32_t>(result_num), static_cast<uint32_t>(result_den));
}

// Унарные операторы 

// Унарный минус
Rational Rational::operator-() const {
    // Проверка на особый случай MIN_INT
    if (numerator == std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при унарном минусе!");
    }
    return Rational(-numerator, denominator);
}

// Обратная дробь (оператор отрицания)
Rational Rational::operator!() const {
    if (numerator == 0) {
        throw RationalException("Невозможно получить обратную дробь к нулю!");
    }

    if (numerator > 0) {
        // Проверка на переполнение при преобразовании
        if (denominator > static_cast<uint32_t>(std::numeric_limits<int32_t>::max())) {
            throw RationalException("Переполнение при получении обратной дроби!");
        }
        return Rational(static_cast<int32_t>(denominator), static_cast<uint32_t>(numerator));
    }
    else {
        // Для отрицательного числителя
        uint32_t abs_numerator = static_cast<uint32_t>(-numerator);
        if (denominator > static_cast<uint32_t>(std::numeric_limits<int32_t>::max())) {
            throw RationalException("Переполнение при получении обратной дроби!");
        }
        return Rational(-static_cast<int32_t>(denominator), abs_numerator);
    }
}

// Операторы сравнения 

// Равенство
bool Rational::operator==(const Rational& other) const {
    return numerator == other.numerator && denominator == other.denominator;
}

// Неравенство
bool Rational::operator!=(const Rational& other) const {
    return !(*this == other);
}

// Меньше
bool Rational::operator<(const Rational& other) const {
    // Приводим к общему знаменателю и сравниваем числители
    int64_t left = static_cast<int64_t>(numerator) * other.denominator;
    int64_t right = static_cast<int64_t>(other.numerator) * denominator;
    return left < right;
}

// Меньше или равно
bool Rational::operator<=(const Rational& other) const {
    return *this < other || *this == other;
}

// Больше
bool Rational::operator>(const Rational& other) const {
    return !(*this <= other);
}

// Больше или равно
bool Rational::operator>=(const Rational& other) const {
    return !(*this < other);
}

// Инкремент и декремент

// Префиксный инкремент
Rational& Rational::operator++() {
    // Увеличиваем дробь на 1 (numerator += denominator)
    int64_t new_numerator = static_cast<int64_t>(numerator) + denominator;

    if (new_numerator > std::numeric_limits<int32_t>::max() ||
        new_numerator < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при инкременте!");
    }

    numerator = static_cast<int32_t>(new_numerator);
    reduce();
    return *this;
}

// Постфиксный инкремент
Rational Rational::operator++(int) {
    Rational temp = *this;
    ++(*this);
    return temp;
}

// Префиксный декремент
Rational& Rational::operator--() {
    // Уменьшаем дробь на 1 (numerator -= denominator)
    int64_t new_numerator = static_cast<int64_t>(numerator) - denominator;

    if (new_numerator > std::numeric_limits<int32_t>::max() ||
        new_numerator < std::numeric_limits<int32_t>::min()) {
        throw RationalException("Переполнение при декременте!");
    }

    numerator = static_cast<int32_t>(new_numerator);
    reduce();
    return *this;
}

// Постфиксный декремент
Rational Rational::operator--(int) {
    Rational temp = *this;
    --(*this);
    return temp;
}

// Составные операторы присваивания 

Rational& Rational::operator+=(const Rational& other) {
    *this = *this + other;
    return *this;
}

Rational& Rational::operator-=(const Rational& other) {
    *this = *this - other;
    return *this;
}

Rational& Rational::operator*=(const Rational& other) {
    *this = *this * other;
    return *this;
}

Rational& Rational::operator/=(const Rational& other) {
    *this = *this / other;
    return *this;
}

// Приведение типов 

// Приведение к double
Rational::operator double() const {
    return static_cast<double>(numerator) / denominator;
}

// Приведение к float
Rational::operator float() const {
    return static_cast<float>(numerator) / denominator;
}

// Ввод/вывод 

// Вывод дроби
ostream& operator<<(ostream& os, const Rational& frac) {
    if (frac.denominator == 1) {
        os << frac.numerator;
    }
    else {
        os << frac.numerator << "/" << frac.denominator;
    }
    return os;
}

// Ввод дроби
istream& operator>>(istream& is, Rational& frac) {
    int32_t num;
    uint32_t den = 1;
    char slash;

    is >> num;
    if (is.peek() == '/') {
        is >> slash >> den;
    }

    frac = Rational(num, den);
    return is;
}

// Вспомогательные методы 

// Строковое представление дроби
string Rational::toString() const {
    std::stringstream ss;
    ss << *this;
    return ss.str();
}

// Получение обратной дроби
Rational Rational::reciprocal() const {
    return !(*this);
}

// Полная информация о дроби
string Rational::getInfo() const {
    std::stringstream ss;
    ss << "Дробь:" << * this;
    if (denominator != 1) {
        ss << " = " << static_cast<double>(*this);
    }
    return ss.str();
}