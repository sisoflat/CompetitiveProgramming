#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int a, b;
  cin >> a >> b;
  if ((a + b) / 10 == 0)cout << 1;
  else cout << 2;
  return 0;
}
