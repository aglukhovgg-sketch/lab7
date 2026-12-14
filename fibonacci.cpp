#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

unsigned long long fibonacci(int n, vector<unsigned long long>& memo) {
    if (n <= 1) {
        return n;
    }

    if (memo[n] != 0) {
        return memo[n];
    }

    memo[n] = fibonacci(n - 1, memo) + fibonacci(n - 2, memo);

    return memo[n];
}

int main() {
    int n;

    cout << "Enter n (0-93): ";
    cin >> n;

    if (n < 0 || n > 93) {
        cout << "Invalid input\n";
        return 1;
    }

    vector<unsigned long long> memo(n + 1, 0);

    cout << "Fibonacci number: " << fibonacci(n, memo) << endl;

    return 0;
}