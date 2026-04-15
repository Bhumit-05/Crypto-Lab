#include <iostream>
using namespace std;

// Function to find modular inverse
int modInverse(int a, int m) {
    a = a % m;
    for (int x = 1; x < m; x++)
        if ((a * x) % m == 1)
            return x;
    return 1;
}

// Function to implement CRT
int chineseRemainder(int num[], int rem[], int k) {
    int prod = 1;

    // Product of all numbers
    for (int i = 0; i < k; i++)
        prod *= num[i];

    int result = 0;

    for (int i = 0; i < k; i++) {
        int pp = prod / num[i];
        result += rem[i] * modInverse(pp, num[i]) * pp;
    }

    return result % prod;
}

int main() {
    int num[] = {3, 4, 5};   // moduli
    int rem[] = {2, 3, 1};   // remainders
    int k = 3;

    int x = chineseRemainder(num, rem, k);

    cout << "Solution x = " << x << endl;

    return 0;
}