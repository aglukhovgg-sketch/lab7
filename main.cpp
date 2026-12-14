#include <iostream>
#include <cmath>
#include <chrono>
#include <stdexcept>
#include "geometry.h"
#include "power.h"

using namespace std;

void geometryMenu() {
    int choice;

    cout << "\n1. Circle area";
    cout << "\n2. Rectangle area";
    cout << "\n3. Triangle area";
    cout << "\nChoose: ";
    cin >> choice;

    double a, b;

    try {
        if (choice == 1) {
            cout << "Radius: ";
            cin >> a;
            cout << "Area: " << circleArea(a) << endl;
        } else if (choice == 2) {
            cout << "Width and height: ";
            cin >> a >> b;
            cout << "Area: " << rectangleArea(a, b) << endl;
        } else if (choice == 3) {
            cout << "Base and height: ";
            cin >> a >> b;
            cout << "Area: " << triangleArea(a, b) << endl;
        } else {
            cout << "Invalid choice\n";
        }
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void powerMenu() {
    double base;
    int exponent;

    cout << "Base: ";
    cin >> base;

    cout << "Exponent: ";
    cin >> exponent;

    try {
        cout << "Recursive: " << recursivePower(base, exponent) << endl;
        cout << "Iterative: " << iterativePower(base, exponent) << endl;
        cout << "std::pow: " << pow(base, exponent) << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void comparePerformance() {
    const int iterations = 100000;
    volatile double result = 0.0;

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations; i++) {
        result = result + recursivePower(1.0001, 100);
    }

    auto recursiveTime = chrono::duration<double, milli>(
        chrono::high_resolution_clock::now() - start
    ).count();

    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations; i++) {
        result = result + iterativePower(1.0001, 100);
    }

    auto iterativeTime = chrono::duration<double, milli>(
        chrono::high_resolution_clock::now() - start
    ).count();

    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < iterations; i++) {
        result = result + pow(1.0001, 100);
    }

    auto standardTime = chrono::duration<double, milli>(
        chrono::high_resolution_clock::now() - start
    ).count();

    cout << "\nPerformance comparison (" << iterations << " iterations):\n";
    cout << "Recursive: " << recursiveTime << " ms\n";
    cout << "Iterative: " << iterativeTime << " ms\n";
    cout << "std::pow: " << standardTime << " ms\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== LAB 8 =====\n";
        cout << "1. Geometry calculations\n";
        cout << "2. Power calculation\n";
        cout << "3. Compare performance\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        cin >> choice;

        switch (choice) {
            case 1:
                geometryMenu();
                break;
            case 2:
                powerMenu();
                break;
            case 3:
                comparePerformance();
                break;
            case 0:
                cout << "Program finished\n";
                break;
            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}