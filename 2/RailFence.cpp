#include <bits/stdc++.h>
using namespace std;

string encryptRailFence(string text, int key){
    vector<string> rail(key);
    int row = 0, dir = 1;

    for(char c : text){
        rail[row] += c;
        if(row == 0) dir = 1;
        else if(row == key-1) dir = -1;
        row += dir;
    }

    string res;
    for(auto &r : rail) res += r;
    return res;
}

string decryptRailFence(string cipher, int key){
    vector<int> pattern(cipher.size());
    int row = 0, dir = 1;

    for(int i = 0; i < cipher.size(); i++){
        pattern[i] = row;
        if(row == 0) dir = 1;
        else if(row == key-1) dir = -1;
        row += dir;
    }

    vector<string> rail(key);
    int idx = 0;
    for(int r = 0; r < key; r++)
        for(int i = 0; i < cipher.size(); i++)
            if(pattern[i] == r)
                rail[r] += cipher[idx++];

    string res;
    vector<int> pos(key, 0);
    for(int r : pattern)
        res += rail[r][pos[r]++];

    return res;
}

int main(){
    cout << encryptRailFence("attack at once", 2) << endl;
    cout << encryptRailFence("GeeksforGeeks ", 3) << endl;
    cout << encryptRailFence("defend the east wall", 3) << endl;

    cout << decryptRailFence("GsGsekfrek eoe", 3) << endl;
    cout << decryptRailFence("atc toctaka ne", 2) << endl;
    cout << decryptRailFence("dnhaweedtees alf  tl", 3) << endl;
}
