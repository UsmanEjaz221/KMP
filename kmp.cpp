#include <iostream>
using namespace std;

void makePiTable(int pi[], char pat[], int size) {
    int i = 1, prevLps = 0;

    while (i < size) {
        if (pat[i] == pat[prevLps]) {
            pi[i] = prevLps + 1;
            prevLps ++;
            i ++;
        }
        else if (prevLps == 0) {    // if we reach the last index in pi table
            pi[i] = 0;
            i ++;
        }
        else {                      // move the pi table index one by one and match
            prevLps = pi[prevLps - 1];
        }
    }
}

int main() {
    string str = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                 "abababababababababababababababababababab"
                 "xyzxyzxyzxyzxyzxyzxyzxyzxyzxyzxyzxyzxyz"
                 "ababcabcabababd"
                 "mnopqrstvuwxyzabcdefghijklmnopqrstuv";
    char pat[] = "ababcabcabababd";
    const int size = sizeof(pat) / sizeof(pat[0]) - 1;
    int pi[size] {0};   // lps table [0, 0, 1, 2, 0]

    makePiTable(pi, pat, size);
    cout << endl << "String: \n";
    for (char c : str) {
        cout << c << " ";
    }
    cout << "\nPattern and Pi table: " << endl;
    for (char c : pat) {
        cout << c << " ";
    }
    cout << endl;
    for (int i : pi) {
        cout << i << " ";
    }

    // matching the pattern with the string
    int i = 0, j = 0;   // to loop through str and pat respectively
    int shift = -1;
    int sizeOfStr = str.length();
    while (i < sizeOfStr) {
        if (str[i] == pat[j]) {
            i ++;
            j ++;
        } else {
            if (j == 0) {       // if we reach the end of pi table and still don't match, move i to next idex
                i++;
            } else {
                j = pi[j - 1];
            }
        }

        if (j == size) {
            shift = i - size;
        }
    }
    (shift != -1) ? cout << "\nMatch found at index: " << shift << endl : cout << "Pattern not found\n";

    return 0;
}