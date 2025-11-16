#include <iostream>
#include <string>
using namespace std;

string encrypt(string text, int shift) {
    string result = "";
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            c = (c - base + shift) % 26 + base;
        }
        result += c;
    }
    return result;
}

string decrypt(string text, int shift) {
    return encrypt(text, 26 - shift); // Reverse shift
}

int main() {
    string text;
    int shift;
    int choice;

    cout << "Shift Cipher (Caesar Cipher)\n";
    cout << "1. Encrypt\n2. Decrypt\nEnter choice: ";
    cin >> choice;
    cin.ignore();

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter shift value: ";
    cin >> shift;

    if (choice == 1) {
        cout << "\nEncrypted Text: " << encrypt(text, shift) << endl;
    } else if (choice == 2) {
        cout << "\nDecrypted Text: " << decrypt(text, shift) << endl;
    } else {
        cout << "Invalid choice!" << endl;
    }

    return 0;
}
