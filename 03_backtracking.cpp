#include <iostream>
#include <string>
using namespace std;

string input;
int pos = 0;

bool match(char c) {
    if (pos < (int)input.size() && input[pos] == c) {
        pos++;
        return true;
    }
    return false;
}

bool A() {
    int start = pos;
    if (match('a') && match('b')) return true;
    pos = start;
    if (match('a') && match('c')) return true;
    pos = start;
    return false;
}

bool S() {
    int start = pos;

    if (match('a') && A() && match('d')) return true;
    pos = start;

    if (match('a') && match('c')) return true;
    pos = start;
    return false;
}

int main() {
    cout << "Grammar: S -> aAd | ac, A -> ab | ac\n";
    cout << "Enter input string: ";
    cin >> input;

    if (S() && pos == (int)input.size())
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
