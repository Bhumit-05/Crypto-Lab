#include <iostream>
using namespace std;

// Function for modular exponentiation
int power(int base, int exp, int mod) {
    int result = 1;
    base = base % mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp = exp / 2;
    }
    return result;
}

// Function to find modular inverse
int modInverse(int e, int phi) {
    for (int d = 1; d < phi; d++)
        if ((e * d) % phi == 1)
            return d;
    return -1;
}

int main() {
    // Step 1: Choose two primes
    int p = 3, q = 11;

    // Step 2: Compute n and phi
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    // Step 3: Choose public key e
    int e = 7;

    // Step 4: Compute private key d
    int d = modInverse(e, phi);

    cout << "Public Key (e, n): (" 
         << e << ", " << n << ")" << endl;

    cout << "Private Key (d, n): (" 
         << d << ", " << n << ")" << endl;

    // Message to sign
    int message = 9;

    // Signing (Digital Signature)
    int signature = power(message, d, n);

    cout << "Digital Signature: "
         << signature << endl;

    // Verification
    int verify = power(signature, e, n);

    if (verify == message)
        cout << "Signature Verified Successfully" << endl;
    else
        cout << "Signature Verification Failed" << endl;

    return 0;
}