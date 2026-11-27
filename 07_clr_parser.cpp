#include <iostream>
#include <string>
using namespace std;

int main() {
    string in;
    cout << "Grammar: S -> CC, C -> cC | d\n";
    cout << "Enter string using c and d: ";
    cin >> in;
    in += '$';

    string action[10][3] = {
        {"s3","s4",""},
        {"","","acc"},
        {"s6","s7",""},
        {"s3","s4",""},
        {"r3","r3",""},
        {"","","r1"},
        {"s6","s7",""},
        {"","","r3"},
        {"r2","r2",""},
        {"","","r2"}
    };
    int go[10][2] = {
        {1,2},{-1,-1},{-1,5},{-1,8},{-1,-1},
        {-1,-1},{-1,9},{-1,-1},{-1,-1},{-1,-1}
    };

    int len[] = {0,2,2,1};
    char lhs[] = {' ','S','C','C'};
    int st[100], top = 0, p = 0;
    st[0] = 0;
    bool accept = false, error = false;

    while (!accept && !error) {
        int state = st[top];
        char a = in[p];
        int col = (a == 'c') ? 0 : (a == 'd') ? 1 : (a == '$') ? 2 : -1;
        if (col < 0 || action[state][col] == "") { error = true; break; }

        string act = action[state][col];
        if (act == "acc") { accept = true; break; }
        if (act[0] == 's') {
            st[++top] = stoi(act.substr(1));
            p++;
        } else {
            int r = stoi(act.substr(1));
            top -= len[r];
            int nt = lhs[r] == 'S' ? 0 : 1;
            int next = go[st[top]][nt];
            if (next < 0) { error = true; break; }
            st[++top] = next;
        }
    }

    cout << (accept ? "String accepted\n" : "String rejected\n");
    return 0;
}
