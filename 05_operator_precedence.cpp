#include <iostream>
#include <string>
#include <vector>
using namespace std;

int precedence(char op) {
    return op == '+' ? 1 : op == '*' ? 2 : 0;
}

bool reduce(vector<char>& values, vector<char>& ops) {
    if (values.size() < 2 || ops.empty()) return false;
    values.pop_back();
    values.pop_back();
    ops.pop_back();
    values.push_back('N');
    return true;
}

int main() {
    string input;
    cout << "Enter expression using i, +, *, (, ): ";
    cin >> input;

    vector<char> values, ops;
    bool expectOperand = true, ok = true;

    for (char c : input) {
        if (c == 'i') {
            if (!expectOperand) { ok = false; break; }
            values.push_back('N');
            expectOperand = false;
        } else if (c == '(') {
            if (!expectOperand) { ok = false; break; }
            ops.push_back(c);
        } else if (c == ')') {
            if (expectOperand) { ok = false; break; }
            while (!ops.empty() && ops.back() != '(')
                if (!reduce(values, ops)) { ok = false; break; }
            if (!ok || ops.empty()) { ok = false; break; }
            ops.pop_back();
            expectOperand = false;
        } else if (c == '+' || c == '*') {
            if (expectOperand) { ok = false; break; }
            while (!ops.empty() && ops.back() != '(' && precedence(ops.back()) >= precedence(c))
                if (!reduce(values, ops)) { ok = false; break; }
            if (!ok) break;
            ops.push_back(c);
            expectOperand = true;
        } else {
            ok = false;
            break;
        }
    }

    if (expectOperand) ok = false;
    while (ok && !ops.empty()) {
        if (ops.back() == '(' || !reduce(values, ops)) ok = false;
    }

    if (ok && values.size() == 1 && values[0] == 'N')
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
