#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    cout << "Enter expression using i, +, *, (, ): ";
    cin >> input;
    input += '$';

    string st = "$E";
    int p = 0;
    bool ok = true;

    while (!st.empty() && ok) {
        char top = st.back();
        char look = input[p];

        if (top == look) {
            st.pop_back();
            p++;
        } else if (top == 'E') {
            if (look == 'i' || look == '(') { st.pop_back(); st += "QT"; }
            else ok = false;
        } else if (top == 'Q') {
            st.pop_back();
            if (look == '+') st += "QT+";
            else if (look != ')' && look != '$') ok = false;
        } else if (top == 'T') {
            if (look == 'i' || look == '(') { st.pop_back(); st += "RF"; }
            else ok = false;
        } else if (top == 'R') {
            st.pop_back();
            if (look == '*') st += "RF*";
            else if (look != '+' && look != ')' && look != '$') ok = false;
        } else if (top == 'F') {
            st.pop_back();
            if (look == 'i') st.push_back('i');
            else if (look == '(') st += ")E(";
            else ok = false;
        } else ok = false;
    }

    if (ok && p == (int)input.size() && st.empty())
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
