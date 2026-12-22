#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int q; cin >> q;
  map<string, int> m;

  int id_cnt = 1;
  rep(i, q){
    string s; cin >> s;
    if (m.contains(s))cout << m[s] << '\n';
    else{
      m[s] = id_cnt;
      cout << m[s] << '\n';
      id_cnt++;
    }

  }
  return 0;
}
