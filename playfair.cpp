#include <bits/stdc++.h>
using namespace std;

void buildKeyMatrix(const string &rawKey,
                    vector<vector<char>> &keyMatrix,
                    vector<pair<int,int>> &charPosition) {
    vector<bool> used(26, false);
    int idx = 0; // position in 5x5 matrix (0..24)

    // Insert key letters (treat J as I)
    for (char ch : rawKey) {
        if (!isalpha(ch)) continue;
        char c = ch;               // assume uppercase already
        if (c == 'J') c = 'I';     // standard Playfair convention
        int ci = c - 'A';
        if (!used[ci]) {
            used[ci] = true;
            keyMatrix[idx/5][idx%5] = c;
            charPosition[ci] = { idx/5, idx%5 };
            idx++;
            if (idx >= 25) break; // safety
        }
    }

    // Fill remaining letters A-Z skipping J
    for (char c = 'A'; c <= 'Z' && idx < 25; ++c) {
        if (c == 'J') continue;
        int ci = c - 'A';
        if (!used[ci]) {
            used[ci] = true;
            keyMatrix[idx/5][idx%5] = c;
            charPosition[ci] = { idx/5, idx%5 };
            idx++;
        }
    }

    // Map J to I coordinates (so charPosition['J'] is valid)
    charPosition['J' - 'A'] = charPosition['I' - 'A'];
}

string refineText(string text) {
    string refined = "";

    for (int i = 0; i < (int)text.size(); ) {
        char a = text[i];
        char b = (i + 1 < (int)text.size()) ? text[i+1] : 'X';

        if (a == b) {
            refined.push_back(a);
            refined.push_back('X');
            i += 1;
        } else {
            refined.push_back(a);
            refined.push_back(b);
            i += 2;
        }
    }

    if (refined.size() % 2 == 1)
        refined.push_back('X');

    return refined;
}

string encrypt(const string &text,
               const vector<vector<char>> &keyMatrix,
               const vector<pair<int,int>> &charPosition) {
    string encryptedText;
    for (int i = 1; i < (int)text.size(); i += 2) {
        auto p1 = charPosition[text[i-1] - 'A'];
        auto p2 = charPosition[text[i]   - 'A'];

        if (p1.first == p2.first) {
            encryptedText.push_back(keyMatrix[p1.first][(p1.second + 1) % 5]);
            encryptedText.push_back(keyMatrix[p2.first][(p2.second + 1) % 5]);
        } else if (p1.second == p2.second) {
            encryptedText.push_back(keyMatrix[(p1.first + 1) % 5][p1.second]);
            encryptedText.push_back(keyMatrix[(p2.first + 1) % 5][p2.second]);
        } else {
            encryptedText.push_back(keyMatrix[p1.first][p2.second]);
            encryptedText.push_back(keyMatrix[p2.first][p1.second]);
        }
    }
    return encryptedText;
}

string decrypt(const string &cipher,
               const vector<vector<char>> &keyMatrix,
               const vector<pair<int,int>> &charPosition) {
    string plain;
    for (int i = 1; i < (int)cipher.size(); i += 2) {
        auto p1 = charPosition[cipher[i-1] - 'A'];
        auto p2 = charPosition[cipher[i]   - 'A'];

        if (p1.first == p2.first) {
            // same row -> shift left
            plain.push_back(keyMatrix[p1.first][(p1.second + 5 - 1) % 5]);
            plain.push_back(keyMatrix[p2.first][(p2.second + 5 - 1) % 5]);
        } else if (p1.second == p2.second) {
            // same column -> shift up
            plain.push_back(keyMatrix[(p1.first + 5 - 1) % 5][p1.second]);
            plain.push_back(keyMatrix[(p2.first + 5 - 1) % 5][p2.second]);
        } else {
            // rectangle -> swap columns
            plain.push_back(keyMatrix[p1.first][p2.second]);
            plain.push_back(keyMatrix[p2.first][p1.second]);
        }
    }
    return plain;
}

// small helper to remove non-letters and map J->I (keeps behaviour safe)
string cleanTextForDecrypt(const string &s) {
    string out;
    for (char c : s) {
        if (!isalpha(c)) continue;
        char ch = c; // assume uppercase already
        if (ch == 'J') ch = 'I';
        out.push_back(ch);
    }
    return out;
}

int main() {
    string text, key;
    cout << "Enter the key (UPPERCASE A-Z): ";
    cin >> key;

    vector<pair<int,int>> charPosition(26, {-1,-1});
    vector<vector<char>> keyMatrix(5, vector<char>(5,' '));
    buildKeyMatrix(key, keyMatrix, charPosition);

    cout << "Key matrix:\n";
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            cout << keyMatrix[i][j] << ' ';
        }
        cout << '\n';
    }

    int choice;
    cout << "\nChoose: 1=Encrypt, 2=Decrypt : ";
    cin >> choice;

    if (choice == 1) {
        cout << "Enter plaintext (UPPERCASE A-Z, no spaces): ";
        cin >> text;               // expects characters only (no spaces)
        // assume uppercase and letters only; you can call cleaning if needed
        text = refineText(text);
        cout << "Refined digraphs: " << text << '\n';
        string cipher = encrypt(text, keyMatrix, charPosition);
        cout << "Ciphertext: " << cipher << '\n';
    } else if (choice == 2) {
        cout << "Enter ciphertext (UPPERCASE A-Z, no spaces): ";
        cin >> text;
        text = cleanTextForDecrypt(text);
        // ciphertext should already be digraphs; just decrypt
        string plainWithFillers = decrypt(text, keyMatrix, charPosition);
        cout << "Plaintext (may include filler 'X'): " << plainWithFillers << '\n';
        // optionally remove filler X's intelligently here if you want
    } else {
        cout << "Invalid choice\n";
    }

    return 0;
}
