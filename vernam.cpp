#include <bits/stdc++.h>
using namespace std;

string encrypt(string s ,string key){
  string d;
  for(int i=0;i<s.size();i++){
    d.push_back(s[i]^key[i]);
  }
  return d;
}
int main(){

  string s;
  printf("ENter the text:");
  getline(cin,s);
  string k;
  printf("ENter the key:");
getline(cin,k);
string e=encrypt(s,k);
string d=encrypt(e,k);
printf("ENcrypted Text:");
for(int i=0;i<s.size();i++){
  printf("%02x ",e[i]);
}
printf("\n");
printf("DecryptedText:");
cout<<d;
}
