#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main(){
  ll n;
  int b, k;
  cin >> n >> b >> k;
  vector<int> c(k);
  rep(i, k)cin >> c[i];

  vector<vector<modint1000000007>>dp(n + 1, vector<modint1000000007>(b));

  rep(l, k)dp[1][c[l] % b]++;
  for(int i = 1; i < n; i++){
    rep(j, b){
      rep(l, k){
        dp[i + 1][(10 * j + c[l]) % b] += dp[i][j];
      }
    }
  }

  cout << dp[n][0].val();

  return 0;
}
