#include <iostream>
#include <string>
using namespace std;

// Generate full key same length as text
string generateFullKey(const string &text, const string &key) {
    string fullKey = "";
    for (int i = 0; i < text.size(); i++) {
        fullKey += key[i % key.length()];
    }
    return fullKey;
}

// Encryption
string encrypt(const string &text, const string &key) {
    string result = "";
    for (int i = 0; i < text.size(); i++) {
        char c = ((text[i] - 'A') + (key[i] - 'A')) % 26 + 'A';
        result += c;
    }
    return result;
}

// Decryption
string decrypt(const string &text, const string &key) {
    string result = "";
    for (int i = 0; i < text.size(); i++) {
        char c = ((text[i] - 'A') - (key[i] - 'A') + 26) % 26 + 'A';
        result += c;
    }
    return result;
}

int main() {
    string text, key;
    int choice;

    cout << "Vigenere Cipher (UPPERCASE ONLY, NO SPACES)\n";
    cout << "1. Encrypt\n2. Decrypt\nEnter choice: ";
    cin >> choice;

    cout << "Enter text (UPPERCASE): ";
    cin >> text;

    cout << "Enter key (UPPERCASE): ";
    cin >> key;

    string fullKey = generateFullKey(text, key);

    if (choice == 1) {
        cout << "\nEncrypted Text: " << encrypt(text, fullKey) << endl;
    }
    else if (choice == 2) {
        cout << "\nDecrypted Text: " << decrypt(text, fullKey) << endl;
    }
    else {
        cout << "Invalid choice!" << endl;
    }

    return 0;
}
