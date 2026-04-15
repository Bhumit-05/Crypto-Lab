#include <iostream>
using namespace std;

int power(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int modInverse(int a, int mod) {
    for (int i = 1; i < mod; i++)
        if ((a * i) % mod == 1)
            return i;
    return -1;
}

int main() {
    int p = 23;
    int g = 5;
    int x = 6;

    int y = power(g, x, p);

    cout << "Public Key (p, g, y): "<< p << ", " << g << ", " << y << endl;

    int m = 15; 
    int k = 10; 

    int c1 = power(g, k, p);
    int c2 = (m * power(y, k, p)) % p;

    cout << "Encrypted message: ("<< c1 << ", " << c2 << ")" << endl;

    int s = power(c1, x, p);
    int s_inv = modInverse(s, p);

    int decrypted = (c2 * s_inv) % p;

    cout << "Decrypted message: "<< decrypted << endl;

    return 0;
}