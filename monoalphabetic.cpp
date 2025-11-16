#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Encrypt using monoalphabetic key
string encrypt(string text, string key) {
    string result = "";

    for (char c : text) {
        if (isalpha(c)) {
            if (isupper(c)) {
                result += toupper(key[c - 'A']);
            } else {
                result += tolower(key[c - 'a']);
            }
        } else {
            result += c;
        }
    }
    return result;
}

// Build reverse substitution key for decryption
string buildReverseKey(string key) {
    string revKey(26, ' ');

    for (int i = 0; i < 26; i++) {
        char encryptedChar = key[i];
        if (isupper(encryptedChar))
            encryptedChar = tolower(encryptedChar);

        revKey[encryptedChar - 'a'] = char('A' + i);
    }
    return revKey;
}

// Decrypt using reverse key
string decrypt(string text, string key) {
    // Build reverse substitution mapping
    string revKey = buildReverseKey(key);
    return encrypt(text,revKey);
}

int main() {
    string text, key;
    int choice;

    cout << "Monoalphabetic Substitution Cipher\n";
    cout << "Key must be 26 letters (e.g., QWERTYUIOPASDFGHJKLZXCVBNM)\n";


    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter 26-letter key: ";
    cin >> key;

    // Convert key to lowercase for uniformity
    for (char &c : key) c = tolower(c);

    if (key.length() != 26) {
        cout << "Invalid key length! Must be 26 letters." << endl;
        return 0;
    }
        string cipher=encrypt(text,key);
        cout << "\nEncrypted Text: " << cipher<< endl;
        cout << "\nDecrypted Text: " << decrypt(cipher, key) << endl;

    return 0;
}
