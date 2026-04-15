#include <iostream>
using namespace std;

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int modInverse(int e, int phi) {
    for (int d = 1; d < phi; d++) {
        if ((d * e) % phi == 1)
            return d;
    }
    return -1;
}

long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int main() {
    int p = 61, q = 53;

    int n = p * q;
    int phi = (p - 1) * (q - 1);

    int e = 17;

    if (gcd(e, phi) != 1) {
        cout << "Invalid e\n";
        return 0;
    }

    int d = modInverse(e, phi);

    cout << "Public Key (e, n): (" << e << ", " << n << ")\n";
    cout << "Private Key (d, n): (" << d << ", " << n << ")\n";

    int message = 65;

    long long encrypted = modExp(message, e, n);
    cout << "Encrypted: " << encrypted << endl;

    long long decrypted = modExp(encrypted, d, n);
    cout << "Decrypted: " << decrypted << endl;

    return 0;
}