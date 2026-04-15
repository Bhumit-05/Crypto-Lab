#include <iostream>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

uint32_t leftRotate(uint32_t value, int bits) {
    return (value << bits) | (value >> (32 - bits));
}

vector<uint8_t> stringToBytes(const string &input) {
    return vector<uint8_t>(input.begin(), input.end());
}

string sha1(const string &input) {
    vector<uint8_t> msg = stringToBytes(input);
    uint64_t original_len = msg.size() * 8;

    msg.push_back(0x80);

    while ((msg.size() * 8) % 512 != 448) {
        msg.push_back(0x00);
    }

    for (int i = 7; i >= 0; i--) {
        msg.push_back((original_len >> (i * 8)) & 0xFF);
    }

    uint32_t h0 = 0x67452301;
    uint32_t h1 = 0xEFCDAB89;
    uint32_t h2 = 0x98BADCFE;
    uint32_t h3 = 0x10325476;
    uint32_t h4 = 0xC3D2E1F0;

    for (size_t i = 0; i < msg.size(); i += 64) {
        uint32_t w[80];

        for (int j = 0; j < 16; j++) {
            w[j] = (msg[i + j*4] << 24) |
                   (msg[i + j*4 + 1] << 16) |
                   (msg[i + j*4 + 2] << 8) |
                   (msg[i + j*4 + 3]);
        }

        for (int j = 16; j < 80; j++) {
            w[j] = leftRotate(w[j-3] ^ w[j-8] ^ w[j-14] ^ w[j-16], 1);
        }

        uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;

        for (int j = 0; j < 80; j++) {
            uint32_t f, k;

            if (j < 20) {
                f = (b & c) | ((~b) & d);
                k = 0x5A827999;
            } else if (j < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (j < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }

            uint32_t temp = leftRotate(a, 5) + f + e + k + w[j];
            e = d;
            d = c;
            c = leftRotate(b, 30);
            b = a;
            a = temp;
        }

        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
    }

    stringstream ss;
    ss << hex << setfill('0')
       << setw(8) << h0
       << setw(8) << h1
       << setw(8) << h2
       << setw(8) << h3
       << setw(8) << h4;

    return ss.str();
}

int main() {
    string input = "hello world";
    cout << "SHA1: " << sha1(input) << endl;
    return 0;
}