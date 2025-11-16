#include <bits/stdc++.h>
using namespace std;

string encrypt(const string &text, int rails) {
    if (rails <= 1) return text;

    int cols = (int)text.size();
    vector<vector<char>> mat(rails, vector<char>(cols, '\0'));

    int row = 0, dir = 1;
    for (int col = 0, idx = 0; col < cols; ++col, ++idx) {
        mat[row][col] = text[idx];
        if (row + dir < 0 || row + dir >= rails) dir = -dir;
        row += dir;
    }

    string cipher;
    for (int r = 0; r < rails; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (mat[r][c] != '\0') cipher.push_back(mat[r][c]);
        }
    }
    return cipher;
}

string decrypt(const string &cipher, int rails) {
    if (rails <= 1) return cipher; 

    int cols = (int)cipher.size();
    vector<vector<char>> mat(rails, vector<char>(cols, '\0'));

    int row = 0, dir = 1;
    for (int col = 0; col < cols; ++col) {
        mat[row][col] = '*';
        if (row + dir < 0 || row + dir >= rails) dir = -dir;
        row += dir;
    }

    int idx = 0;
    for (int r = 0; r < rails; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (mat[r][c] == '*' && idx < (int)cipher.size()) {
                mat[r][c] = cipher[idx++];
            }
        }
    }

    string plain;
    row = 0; dir = 1;
    for (int col = 0; col < cols; ++col) {
        if (mat[row][col] != '\0') plain.push_back(mat[row][col]);
        if (row + dir < 0 || row + dir >= rails) dir = -dir;
        row += dir;
    }

    return plain;
}

int main() {
    string text;
    int rails;

    cout << "Enter the text: ";
    getline(cin, text);

    cout << "Enter the number of rails: ";
    if (!(cin >> rails)) return 0;

    string cipher = encrypt(text, rails);
    cout << "Encrypted: " << cipher << endl;

    string recovered = decrypt(cipher, rails);
    cout << "Decrypted: " << recovered << endl;
    return 0;
}
