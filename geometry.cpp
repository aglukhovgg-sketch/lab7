#include "geometry.h"
#include <stdexcept>

double circleArea(double radius, double pi) {
    if (radius < 0 || pi <= 0) {
        throw std::invalid_argument("Invalid circle parameters");
    }

    return pi * radius * radius;
}

double rectangleArea(double width, double height) {
    if (width < 0 || height < 0) {
        throw std::invalid_argument("Invalid rectangle parameters");
    }

    return width * height;
}

double triangleArea(double base, double height) {
    if (base < 0 || height < 0) {
        throw std::invalid_argument("Invalid triangle parameters");
    }

    return base * height / 2.0;
}