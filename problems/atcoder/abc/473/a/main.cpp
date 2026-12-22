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
  vector<int>a(n);
  rep(i, n)cin >> a[i];
  int sum = 0;
  for (int i = n / 2;i < n;i++){
    sum += a[i];
  }
  cout << sum;
  return 0;
}
