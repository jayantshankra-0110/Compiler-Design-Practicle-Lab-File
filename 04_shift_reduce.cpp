#include <iostream>
#include <string>
using namespace std;

int main() {
    string input, st = "";
    cout << "Grammar: E -> E+E | E*E | i\n";
    cout << "Enter expression (use i for identifier): ";
    cin >> input;
    input += '$';

    int p = 0;
    cout << "\nStack\tInput\tAction\n";

    while (true) {
        if (p < (int)input.size() && input[p] != '$') {
            st += input[p++];
            cout << st << "\t" << input.substr(p) << "\tShift\n";
        }

        bool reduced = true;
        while (reduced) {
            reduced = false;
            if (!st.empty() && st.back() == 'i') {
                st.pop_back();
                st += 'E';
                cout << st << "\t" << input.substr(p) << "\tReduce E->i\n";
                reduced = true;
            } else if (st.size() >= 3 && st.substr(st.size()-3) == "E+E") {
                st.erase(st.size()-3);
                st += 'E';
                cout << st << "\t" << input.substr(p) << "\tReduce E->E+E\n";
                reduced = true;
            } else if (st.size() >= 3 && st.substr(st.size()-3) == "E*E") {
                st.erase(st.size()-3);
                st += 'E';
                cout << st << "\t" << input.substr(p) << "\tReduce E->E*E\n";
                reduced = true;
            }
        }

        if (p == (int)input.size()-1) break;
    }

    if (st == "E")
        cout << "String accepted\n";
    else
        cout << "String rejected\n";
    return 0;
}
