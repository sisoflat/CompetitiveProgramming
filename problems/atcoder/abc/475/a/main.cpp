#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  string s;
  cin>>s;
  rep(i,s.length()){
    cout<<s[i];
    if(i!=(int)s.length()-1)cout<<'o';
  }
  return 0;
}