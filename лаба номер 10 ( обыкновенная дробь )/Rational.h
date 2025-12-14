#ifndef RATIONAL_H
#define RATIONAL_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdint>
  
// Класс для обработки исключительных ситуаций
class RationalException : public std::exception {
private:
    std::string message;
public:
    RationalException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Класс для работы с обыкновенными дробями
class Rational {
private:
    int32_t numerator{};      // числитель (хранит знак)
    uint32_t denominator{1};   // знаменатель (всегда > 0)

    // Вспомогательные методы
    int32_t gcd(int32_t a, int32_t b) const;  // НОД
    void reduce();          // Сокращение дроби
    void normalize();       // Приведение к канонической форме

public:
    // Конструкторы 
    Rational();                           // По умолчанию: 0/1
    Rational(int32_t num);                // Целое число
    Rational(int32_t num, uint32_t den);  // Числитель и знаменатель
    Rational(const Rational& other);      // Копирующий конструктор


    // Оператор присваивания 
    Rational& operator=(const Rational& other);

    // Методы доступа 
    int32_t getNumerator() const { return numerator; }
    uint32_t getDenominator() const { return denominator; }

    // Арифметические операторы с дробями 
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;

    // Унарные операторы 
    Rational operator-() const;  // Унарный минус
    Rational operator!() const;  // Обратная дробь

    // Операторы сравнения 
    bool operator==(const Rational& other) const;
    bool operator!=(const Rational& other) const;
    bool operator<(const Rational& other) const;
    bool operator<=(const Rational& other) const;
    bool operator>(const Rational& other) const;
    bool operator>=(const Rational& other) const;

    // Инкремент и декремент 
    Rational& operator++();      // Префиксный инкремент
    Rational operator++(int);    // Постфиксный инкремент
    Rational& operator--();      // Префиксный декремент
    Rational operator--(int);    // Постфиксный декремент

    // Составные операторы присваивания 
    Rational& operator+=(const Rational& other);
    Rational& operator-=(const Rational& other);
    Rational& operator*=(const Rational& other);
    Rational& operator/=(const Rational& other);

    // Приведение типов
    explicit operator double() const;
    explicit operator float() const;

    // Ввод/вывод 
    friend std::ostream& operator<<(std::ostream& os, const Rational& frac);
    friend std::istream& operator>>(std::istream& is, Rational& frac);

    // Вспомогательные методы 
    std::string toString() const;        // Строковое представление
    Rational reciprocal() const;         // Получение обратной дроби
    std::string getInfo() const;         // Информация о дроби
};

#endif // RATIONAL_H