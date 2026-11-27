#include <iostream>
#include <string>
using namespace std;

int main() {
    string in;
    cout << "Grammar: S -> CC, C -> cC | d\n";
    cout << "Enter string using c and d: ";
    cin >> in;
    in += '$';

    string action[7][3] = {
        {"s3", "s4", ""},
        {"", "", "acc"},
        {"s3", "s4", ""},
        {"s3", "s4", ""},
        {"r3", "r3", "r3"},
        {"", "", "r1"},
        {"r2", "r2", "r2"}
    };
    int go[7][2] = {
        {1,2}, {-1,-1}, {-1,5}, {-1,6}, {-1,-1}, {-1,-1}, {-1,-1}
    };

    int prodLen[] = {0,2,2,1};
    char prodLeft[] = {' ','S','C','C'};
    int states[100], top = 0, p = 0;
    states[0] = 0;
    bool accepted = false, error = false;

    while (!accepted && !error) {
        int s = states[top];
        char a = in[p];
        int col = (a == 'c') ? 0 : (a == 'd') ? 1 : (a == '$') ? 2 : -1;
        if (col < 0 || action[s][col] == "") { error = true; break; }

        string act = action[s][col];
        if (act == "acc") { accepted = true; break; }

        if (act[0] == 's') {
            states[++top] = stoi(act.substr(1));
            p++;
        } else {
            int r = stoi(act.substr(1));
            top -= prodLen[r];
            int nt = (prodLeft[r] == 'S') ? 0 : 1;
            int next = go[states[top]][nt];
            if (next < 0) { error = true; break; }
            states[++top] = next;
        }
    }

    cout << (accepted ? "String accepted\n" : "String rejected\n");
    return 0;
}
