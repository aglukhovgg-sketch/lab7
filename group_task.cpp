#include <iostream>
#include <string>
#include <map>
#include <cstdint>

using namespace std;

u32string toUtf32(const string& s) {
    u32string result;

    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        char32_t ch = 0;
        int len = 0;

        if (c < 128) {
            ch = c;
            len = 1;
        } else if ((c & 0xE0) == 0xC0) {
            ch = c & 0x1F;
            len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            ch = c & 0x0F;
            len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            ch = c & 0x07;
            len = 4;
        } else {
            i++;
            continue;
        }

        if (i + len > s.size()) break;

        for (int j = 1; j < len; j++) {
            ch = (ch << 6) | (static_cast<unsigned char>(s[i + j]) & 0x3F);
        }

        result += ch;
        i += len;
    }

    return result;
}

string toUtf8(char32_t ch) {
    string result;

    if (ch < 0x80) {
        result += static_cast<char>(ch);
    } else if (ch < 0x800) {
        result += static_cast<char>(0xC0 | (ch >> 6));
        result += static_cast<char>(0x80 | (ch & 0x3F));
    } else if (ch < 0x10000) {
        result += static_cast<char>(0xE0 | (ch >> 12));
        result += static_cast<char>(0x80 | ((ch >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (ch & 0x3F));
    } else {
        result += static_cast<char>(0xF0 | (ch >> 18));
        result += static_cast<char>(0x80 | ((ch >> 12) & 0x3F));
        result += static_cast<char>(0x80 | ((ch >> 6) & 0x3F));
        result += static_cast<char>(0x80 | (ch & 0x3F));
    }

    return result;
}

bool isLetter(char32_t ch) {
    return (ch >= U'a' && ch <= U'z') ||
           (ch >= U'A' && ch <= U'Z') ||
           (ch >= U'а' && ch <= U'я') ||
           (ch >= U'А' && ch <= U'Я') ||
           ch == U'ё' || ch == U'Ё';
}

char32_t toLower(char32_t ch) {
    if (ch >= U'A' && ch <= U'Z') return ch + 32;
    if (ch >= U'А' && ch <= U'Я') return ch + 32;
    if (ch == U'Ё') return U'ё';
    return ch;
}

int main() {
    string text;
    map<char32_t, int> frequency;

    cout << "Введите текст:\n";
    getline(cin, text);

    u32string characters = toUtf32(text);

    for (char32_t ch : characters) {
        if (isLetter(ch)) {
            frequency[toLower(ch)]++;
        }
    }

    cout << "\nЧастота букв:\n";

    for (const auto& item : frequency) {
        cout << toUtf8(item.first) << ": " << item.second << endl;
    }

    return 0;
}

