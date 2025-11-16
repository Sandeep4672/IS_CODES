#include <bits/stdc++.h>
using namespace std;

string encrypt(string &text, string &key){
    int cols = key.size();
    int rows = ceil((double)text.size() / cols);

    // Fill matrix row-wise
    vector<vector<char>> mat(rows, vector<char>(cols, '_'));
    int idx = 0;
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            if (idx < text.size()) mat[i][j] = text[idx++];
        }
    }

    // Convert key characters to numeric order
    cout<<endl;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            cout<<mat[i][j]<<" ";
        }
        cout<<endl;
    }
    vector<pair<char,int>> order;
    for(int i = 0; i < cols; i++)
        order.push_back({key[i], i});

    sort(order.begin(), order.end()); // sort columns by key

    // Read columns in key order
    string encrypted = "";
    for(auto &p : order){
        int col = p.second;
        for(int r = 0; r < rows; r++)
            encrypted.push_back(mat[r][col]);
    }

    return encrypted;
}

string decrypt(string &text,string &key){
    int cols = key.size();
    int rows = ceil((double)text.size() / cols);
    vector<vector<char>> mat(rows, vector<char>(cols, '_'));
    int index=0;
    vector<pair<char,int>>order;
    for(int i=0;i<cols;i++){
        order.push_back({key[i],i});
    }
    sort(order.begin(),order.end());
    for(auto it:order){
        int j=it.second;
        for(int i=0;i<rows && index<text.size();i++){
            mat[i][j]=text[index++];
        }
    }
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++)
        cout<<mat[i][j]<<" ";
        cout<<endl;
    }
    string decryptedText;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            if(mat[i][j]!='_')
            decryptedText.push_back(mat[i][j]);
        }
    }
    return decryptedText;
}

int main(){
    string text, key;

    cout << "Enter text: ";
    getline(cin,text);
    cout << "Enter key: ";
    cin >> key;
    string cipher=encrypt(text,key);
    cout << "Encrypted: " << cipher << endl;
    string plain_text=decrypt(cipher,key);
    cout<<" Decrypted: "<<plain_text<<endl;
}