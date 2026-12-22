#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int n, k;
  cin >> n >> k;
  vector<int> A_cnt(k);
  rep(i, n){
    int a; cin >> a; a--;
    A_cnt[a]++;
  }
  int max = 0;
  rep(i, k)if (max < A_cnt[i])max = A_cnt[i];
  int ans = 0;
  rep(i, k){
    if (A_cnt[i] == max || A_cnt[i] == max - 1) ans++;
  }
  cout << ans;
  return 0;
}
