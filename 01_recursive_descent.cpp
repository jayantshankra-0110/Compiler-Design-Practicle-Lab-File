#include <iostream>
#include <string>
using namespace std;

string s;
int pos = 0;

bool E();
bool T();
bool F();

bool E() {
    if (!T()) return false;
    while (pos < (int)s.size() && s[pos] == '+') {
        pos++;
        if (!T()) return false;
    }
    return true;
}

bool T() {
    if (!F()) return false;
    while (pos < (int)s.size() && s[pos] == '*') {
        pos++;
        if (!F()) return false;
    }
    return true;
}

bool F() {
    if (pos >= (int)s.size()) return false;
    if (s[pos] == 'i') {
        pos++;
        return true;
    }
    if (s[pos] == '(') {
        pos++;
        if (!E()) return false;
        if (pos >= (int)s.size() || s[pos] != ')') return false;
        pos++;
        return true;
    }
    return false;
}

int main() {
    cout << "Enter expression (use i for identifier): ";
    cin >> s;
    if (E() && pos == (int)s.size())
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
