#include <iostream>
#include <numeric>
#include <windows.h>

using namespace std;

class Fraction {
private:
    int num;
    int den;

    void reduce() {
        if (den < 0) {
            num = -num;
            den = -den;
        }
        int g = gcd(num, den);
        num /= g;
        den /= g;
    }

public:
    Fraction(int n = 0, int d = 1) {
        if (d == 0) d = 1;
        num = n;
        den = d;
        reduce();
    }

    int getNum()  { return num; }
    int getDen()  { return den; }

    Fraction operator+(Fraction& other)  {
        int newNum = num * other.den + other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator-(Fraction& other)  {
        int newNum = num * other.den - other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator*(Fraction& other)  {
        return Fraction(num * other.num, den * other.den);
    }

    Fraction operator/(Fraction& other)  {
        return Fraction(num * other.den, den * other.num);
    }

    Fraction operator-() {
        return Fraction(-num, den);
    }

    Fraction& operator++() {
        num += den;
        reduce();
        return *this;
    }

    Fraction operator++(int) {
        Fraction temp = *this;
        num += den;
        reduce();
        return temp;
    }

    Fraction& operator--() {
        num -= den;
        reduce();
        return *this;
    }

    Fraction operator--(int) {
        Fraction temp = *this;
        num -= den;
        reduce();
        return temp;
    }
};

ostream& operator<<(ostream& os,  Fraction f) {
    os << f.getNum() << '/' << f.getDen();
    return os;
}

int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n1, d1, n2, d2;
    cout << "¬ведите числитель дроби 1: ";
    cin >> n1;
    cout << "¬ведите знаменатель дроби 1: ";
    cin >> d1;
    cout << "¬ведите числитель дроби 2: ";
    cin >> n2;
    cout << "¬ведите знаменатель дроби 2: ";
    cin >> d2;

    Fraction f1(n1, d1);
    Fraction f2(n2, d2);

    cout << f1 << " + " << f2 << " = " << (f1 + f2) << '\n';
    cout << f1 << " - " << f2 << " = " << (f1 - f2) << '\n';
    cout << f1 << " * " << f2 << " = " << (f1 * f2) << '\n';
    cout << f1 << " / " << f2 << " = " << (f1 / f2) << '\n';

    f1 = Fraction(n1, d1);
    Fraction res1 = ++f1 * f2;
    cout << "++" << n1 << '/' << d1 << " * " << f2 << " = " << res1 << '\n';
    cout << "«начение дроби 1 = " << f1 << '\n';
    Fraction oldF1 = f1;
    Fraction res2 = f1-- * f2;
    cout << oldF1 << "-- * " << f2 << " = " << res2 << '\n';
    cout << "«начение дроби 1 = " << f1 << '\n';
    return 0;
}
