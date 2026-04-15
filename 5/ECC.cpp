#include <iostream>
using namespace std;

int a = 2, b = 3, p = 97;

struct Point {
    int x, y;
    bool inf;
};

int modInverse(int n) {
    n = n % p;
    for (int i = 1; i < p; i++)
        if ((n * i) % p == 1)
            return i;
    return -1;
}

Point add(Point P, Point Q) {
    if (P.inf) return Q;
    if (Q.inf) return P;

    int m;

    if (P.x == Q.x && P.y == Q.y) {
        int num = (3 * P.x * P.x + a) % p;
        int den = modInverse(2 * P.y);
        m = (num * den) % p;
    } else {
        int num = (Q.y - P.y) % p;
        int den = modInverse(Q.x - P.x);
        m = (num * den) % p;
    }

    if (m < 0) m += p;

    int xr = (m * m - P.x - Q.x) % p;
    int yr = (m * (P.x - xr) - P.y) % p;

    if (xr < 0) xr += p;
    if (yr < 0) yr += p;

    return {xr, yr, false};
}

Point multiply(Point P, int k) {
    Point R = {0, 0, true};

    for (int i = 0; i < k; i++)
        R = add(R, P);

    return R;
}

int main() {
    Point G = {3, 6, false};

    int privateKey = 5;

    Point publicKey = multiply(G, privateKey);

    cout << "Public Key: (" << publicKey.x << ", " << publicKey.y << ")" << endl;

    Point M = {10, 7, false};

    int k = 2;

    Point C1 = multiply(G, k);
    Point kPb = multiply(publicKey, k);
    Point C2 = add(M, kPb);

    cout << "Encrypted C1: (" << C1.x << ", " << C1.y << ")" << endl;
    cout << "Encrypted C2: (" << C2.x << ", " << C2.y << ")" << endl;

    Point dC1 = multiply(C1, privateKey);
    dC1.y = (-dC1.y) % p;
    if (dC1.y < 0) dC1.y += p;

    Point decrypted = add(C2, dC1);

    cout << "Decrypted Message: (" << decrypted.x << ", " << decrypted.y << ")" << endl;

    return 0;
}