#include <iostream>
#include <string>
using namespace std;

// Simple encryption (simulation)
string encrypt(string msg, string key) {
    return msg + "_enc_" + key;
}

// Simple decryption (simulation)
string decrypt(string msg, string key) {
    return msg.substr(0, msg.find("_enc_"));
}

int main() {

    string clientID = "Client1";
    string serviceID = "Server1";

    string clientKey = "Kc";
    string tgsKey = "Ktgs";
    string serviceKey = "Ks";

    // Step 1: Client → Authentication Server (AS)
    cout << "Client requests Ticket Granting Ticket (TGT)\n";

    // Step 2: AS → Client
    string TGT = encrypt(clientID + "_TGS", tgsKey);
    string sessionKey1 = "Kc_tgs";

    cout << "AS sends TGT and Session Key\n";

    // Step 3: Client → TGS
    cout << "Client sends TGT to TGS requesting service\n";

    // Step 4: TGS → Client
    string serviceTicket =
        encrypt(clientID + "_" + serviceID, serviceKey);

    string sessionKey2 = "Kc_s";

    cout << "TGS sends Service Ticket\n";

    // Step 5: Client → Service Server
    cout << "Client sends Service Ticket to Server\n";

    // Step 6: Server validates
    string decryptedTicket =
        decrypt(serviceTicket, serviceKey);

    cout << "Server decrypted ticket: "
         << decryptedTicket << endl;

    cout << "Authentication Successful\n";

    return 0;
}