#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n;
  cin >> n;
  string s;
  cin >> s;

  int maxR=0,countR=0;
  rep(i,n){
    if(s[i]=='S'){
      if(maxR<countR) maxR=countR;
      countR=0;
    }else if(s[i]=='R'){
      countR++;
    }
  }
  if(maxR<countR) maxR=countR;
  cout<<maxR;

  return 0;
}