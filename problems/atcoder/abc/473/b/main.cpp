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
  vector<int> A_cnt(101);
  rep(i, n){
    int a;
    cin >> a;
    A_cnt[a]++;
  }
  int ans = 0;
  rep(i, 101){
    if (A_cnt[i] % 2 == 1)ans += i;
  }
  cout << ans;
  return 0;
}
