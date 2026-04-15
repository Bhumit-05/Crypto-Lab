#include <iostream>
#include <cmath>
using namespace std;

long long power(long long base, long long exp, long long mod)
{
    long long result = 1;
    base = base % mod;

    while(exp > 0)
    {
        if(exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp >> 1;
        base = (base * base) % mod;
    }

    return result;
}

int main()
{
    long long p = 23;
    long long g = 5;

    long long a = 6;
    long long b = 15;

    long long m1 = 7;
    long long m2 = 11;

    long long A = power(g, a, p);
    long long B = power(g, b, p);

    long long M1 = power(g, m1, p);
    long long M2 = power(g, m2, p);

    cout << "Public values:\n";
    cout << "p = " << p << endl;
    cout << "g = " << g << endl;

    cout << "\nAlice sends A = " << A << endl;
    cout << "Mallory intercepts and sends M1 = " << M1 << " to Bob\n";

    cout << "\nBob sends B = " << B << endl;
    cout << "Mallory intercepts and sends M2 = " << M2 << " to Alice\n";

    long long keyAlice = power(M2, a, p);
    long long keyBob = power(M1, b, p);

    long long keyMalloryWithAlice = power(A, m2, p);
    long long keyMalloryWithBob = power(B, m1, p);

    cout << "\nShared key computed by Alice: " << keyAlice << endl;
    cout << "Shared key computed by Bob: " << keyBob << endl;

    cout << "\nMallory-Alice key: " << keyMalloryWithAlice << endl;
    cout << "Mallory-Bob key: " << keyMalloryWithBob << endl;

    return 0;
}