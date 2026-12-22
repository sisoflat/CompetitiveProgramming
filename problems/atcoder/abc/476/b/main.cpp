#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n;
  cin>>n;
  string s,t;
  cin>>s>>t;

  bool ok=true;
  rep(i,n){
    if(t[i]!='*'){
      if(t[i]!=s[i]){
        ok=false;
        break;
      }
    }
  }
  if(ok)cout<<"Yes";
  else cout<<"No";
  return 0;
}