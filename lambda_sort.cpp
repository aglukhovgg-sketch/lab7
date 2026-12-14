#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int n;

    cout << "Number of strings: ";
    cin >> n;

    if (n < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    cin.ignore();

    vector<string> words(n);

    for (int i = 0; i < n; i++) {
        getline(cin, words[i]);
    }

    sort(words.begin(), words.end(), [](const string& a, const string& b) {
        if (a.length() == b.length()) {
            return a < b;
        }

        return a.length() < b.length();
    });

    cout << "\nSorted strings:\n";

    for (const string& word : words) {
        cout << word << endl;
    }

    return 0;
}