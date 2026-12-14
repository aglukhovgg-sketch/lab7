#include "power.h"
#include <stdexcept>

double recursiveHelper(double base, long long exponent) {
    if (exponent == 0) {
        return 1.0;
    }

    double half = recursiveHelper(base, exponent / 2);

    if (exponent % 2 == 0) {
        return half * half;
    }

    return half * half * base;
}

double recursivePower(double base, int exponent) {
    if (base == 0 && exponent < 0) {
        throw std::invalid_argument("Zero cannot have a negative exponent");
    }

    long long exp = exponent;
    bool negative = exp < 0;

    if (negative) {
        exp = -exp;
    }

    double result = recursiveHelper(base, exp);

    return negative ? 1.0 / result : result;
}

double iterativePower(double base, int exponent) {
    if (base == 0 && exponent < 0) {
        throw std::invalid_argument("Zero cannot have a negative exponent");
    }

    long long exp = exponent;
    bool negative = exp < 0;

    if (negative) {
        exp = -exp;
    }

    double result = 1.0;

    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }

        base *= base;
        exp /= 2;
    }

    return negative ? 1.0 / result : result;
}