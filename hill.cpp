#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> createKeyMatrix(const string &key) {
    int n = sqrt(key.size());
    vector<vector<int>> M(n, vector<int>(n));
    int k = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i][j] = key[k++] - 'A';
    return M;
}

int modInverse(int a, int m) {
    a = (a % m + m) % m;
    for (int x = 1; x < m; x++)
        if ((a * x) % m == 1) return x;
    return -1;
}

int determinant(vector<vector<int>> A, int n) {
    if (n == 1) return A[0][0];
    if (n == 2) return A[0][0] * A[1][1] - A[0][1] * A[1][0];

    int det = 0;

    for (int col = 0; col < n; col++) {
        vector<vector<int>> sub(n - 1, vector<int>(n - 1));

        for (int i = 1; i < n; i++) {
            int mcol = 0;
            for (int j = 0; j < n; j++) {
                if (j == col) continue;
                sub[i - 1][mcol++] = A[i][j];
            }
        }

        int sign = (col % 2 == 0 ? 1 : -1);
        det += sign * A[0][col] * determinant(sub, n - 1);
    }
    return det;
}

vector<vector<int>> adjoint(vector<vector<int>> A, int n) {
    vector<vector<int>> adj(n, vector<int>(n));

    if (n == 1) {
        adj[0][0] = 1;
        return adj;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            vector<vector<int>> sub(n - 1, vector<int>(n - 1));
            int r = 0;

            for (int row = 0; row < n; row++) {
                if (row == i) continue;

                int c = 0;
                for (int col = 0; col < n; col++) {
                    if (col == j) continue;

                    sub[r][c++] = A[row][col];
                }
                r++;
            }

            int sign = ((i + j) % 2 == 0 ? 1 : -1);
            adj[j][i] = sign * determinant(sub, n - 1);   // note transpose
        }
    }
    return adj;
}

vector<vector<int>> inverseMatrix(vector<vector<int>> A, int n) {
    int det = determinant(A, n);
    det = (det % 26 + 26) % 26;
    int invDet = modInverse(det, 26);

    if (invDet == -1) return {};

    vector<vector<int>> adj = adjoint(A, n);
    vector<vector<int>> inv(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int val = (adj[i][j] % 26 + 26) % 26;
            inv[i][j] = (invDet * val) % 26;
        }

    return inv;
}

string processHill(const string &text, const vector<vector<int>> &M, int n) {
    string t = text;
    while (t.size() % n) t.push_back('X');

    string out;

    for (size_t i = 0; i < t.size(); i += n) {
        vector<int> block(n), res(n, 0);

        for (int j = 0; j < n; j++)
            block[j] = t[i + j] - 'A';

        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                res[r] = (res[r] + M[r][c] * block[c]) % 26;

        for (int x : res)
            out.push_back(char(x + 'A'));
    }

    return out;
}

int main() {
    cout << "Enter 1 to Encrypt, 2 to Decrypt: ";
    int choice; 
    cin >> choice;

    cout << "Enter the text (UPPERCASE only, A-Z): ";
    string text; 
    cin >> text;

    cout << "Enter the key (length must be perfect square, uppercase A-Z): ";
    string key; 
    cin >> key;

    int n = sqrt(key.size());
    if (n * n != (int)key.size()) {
        cout << "Invalid key length\n";
        return 0;
    }

    auto K = createKeyMatrix(key);

    if (choice == 1) {
        cout << "Encrypted text: " << processHill(text, K, n) << "\n";

    } else if (choice == 2) {
        auto invK = inverseMatrix(K, n);
        if (invK.empty()) {
            cout << "Key is not invertible mod 26\n";
            return 0;
        }
        cout << "Decrypted text: " << processHill(text, invK, n) << "\n";
    } else {
        cout << "Invalid choice\n";
    }

    return 0;
}
