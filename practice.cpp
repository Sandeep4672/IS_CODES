#include<bits/stdc++.h>
using namespace std;


int modInverse(int a){
    for(int x=1;x<26;x++){
        if(a*x%26==1)return x;
    }
    return -1;
}

vector<vector<int>> buildKeyMatrix(string &k){
    int n=sqrt(k.size());
    vector<vector<int>>key(n,vector<int>(n));
    for(int i=0;i<k.size();i++){
        key[i/n][i%n]=k[i]-'A';
    }
    return key;
}

int determinant(vector<vector<int>>A,int n){
    if(n==1)return A[0][0];
    if(n==2)return A[0][0]*A[1][1]-A[0][1]*A[1][0];
    int det=0;
    for(int col=0;col<n;col++){
        vector<vector<int>>sub(n-1,vector<int>(n-1));
        for(int i=1;i<n;i++){
            int mcol=0;
            for(int j=0;j<n;j++){
                if(j==col)continue;
                sub[i-1][mcol++]=A[i][j];
            }
        }
        int sign=(col%2==0)?1:-1;
        det+=sign*A[0][col]*determinant(sub,n-1);
    }
    return det;
}

vector<vector<int>>adjoint(vector<vector<int>>&A,int n){
    vector<vector<int>>adj(n,vector<int>(n));

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            vector<vector<int>>sub(n-1,vector<int>(n-1));
            int r=0;
            for(int row=0;row<n;row++){
                if(row==i)continue;
                int c=0;
                for(int col=0;col<n;col++){
                    if(col==j)continue;
                    sub[r][c++]=A[row][col];
                }
                r++;
            }
            int sign=((i+j)%2==0)?1:-1;
            adj[j][i]=sign*determinant(sub,n-1);
        }
    }
    return adj;
}

string encrypt(string &text,vector<vector<int>>&key,int n){
    string cipher;
    for(int i=0;i<text.size();i+=n){
        vector<int>block(n);
        for(int j=0;j<n;j++)
        block[j]=text[i+j]-'A';
        for(int c=0;c<n;c++){
            int sum=0;
            for(int r=0;r<n;r++){
                sum+=block[r]*key[r][c];
            }
            sum=sum%26;
            cipher.push_back(sum+'A');
        }

    }
    return cipher;


}


vector<vector<int>> inverse(vector<vector<int>>&key,int n){
    vector<vector<int>>inv(n,vector<int>(n));
    int det=determinant(key,n);
    det=(det%26+26)%26;
    int detI=modInverse(det);
    vector<vector<int>>adj=adjoint(key,n);

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int value=(adj[i][j]%26+26)%26;
            inv[i][j]=(detI*value)%26;
        }
    }
    return inv;
}

int main(){
    string text;
    cout<<"Enter the plaintext:";
    cin>>text;
    string k;
    cout<<"Enter the key:";
    cin>>k;
    vector<vector<int>>key=buildKeyMatrix(k);
    int n=key.size();
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cout<<key[i][j]<<" ";
        }
        cout<<endl;
    }

    string cipher=encrypt(text,key,n);
    cout<<cipher<<endl;
    vector<vector<int>>inv=inverse(key,n);
    string plain=encrypt(cipher,inv,n);
    cout<<plain<<endl;
    return 0;
}