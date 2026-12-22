#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int n;
  cin >> n;
  vector<int> p(n);
  rep(i, n)cin >> p[i];

  rep(i, (n - 1) / 10){
    rep(j, 10){
      if (p[i * 10 + j] > (i + 1) * 10){
        cout << "No";
        return 0;
      }
    }
  }
  rep(j, n % 10){
    int i = (n - 1) / 10;
    if (p[i * 10 + j] > (i + 1) * 10){
      cout << "No";
      return 0;
    }
  }
  cout << "Yes";
  return 0;
}
