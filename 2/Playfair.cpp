#include <iostream>
using namespace std;

char mat[5][5];

void buildMatrix(string key) {
    bool used[26] = {0};
    key += "ABCDEFGHIKLMNOPQRSTUVWXYZ"; // no J
    int k = 0;

    for (char c : key) {
        if (c == 'J') c = 'I';
        if (!used[c - 'A']) {
            mat[k / 5][k % 5] = c;
            used[c - 'A'] = true;
            k++;
        }
    }
}

pair<int,int> find(char c) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (mat[i][j] == c)
                return {i, j};
    return {-1, -1};
}

string encrypt(string text) {
    string res = "";
    for (int i = 0; i < text.size(); i += 2) {
        char a = text[i], b = text[i + 1];
        auto [r1, c1] = find(a);
        auto [r2, c2] = find(b);

        if (r1 == r2)
            res += mat[r1][(c1 + 1) % 5], res += mat[r2][(c2 + 1) % 5];
        else if (c1 == c2)
            res += mat[(r1 + 1) % 5][c1], res += mat[(r2 + 1) % 5][c2];
        else
            res += mat[r1][c2], res += mat[r2][c1];
    }
    return res;
}

int main() {
    string key = "MONARCHY";
    string text = "BALLOON"; // already prepared

    buildMatrix(key);
    cout << "Encrypted Text: " << encrypt(text) << endl;
}