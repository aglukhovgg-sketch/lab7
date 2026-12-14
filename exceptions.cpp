#include <iostream>
#include <stdexcept>
#include "geometry.h"

using namespace std;

int main() {
    int choice;
    double a, b;

    cout << "1. Circle area\n";
    cout << "2. Rectangle area\n";
    cout << "3. Triangle area\n";
    cout << "Choose: ";
    cin >> choice;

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
    } catch (const invalid_argument& e) {
        cout << "Invalid input: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}