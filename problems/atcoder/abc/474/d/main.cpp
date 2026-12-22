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
  vector<int>A(n), B(n);
  rep(i, n)cin >> A[i];
  rep(i, n)cin >> B[i];

  vector<ll>A_B(n);
  ll max = 0;
  rep(i, n){
    ll a_b = A[i] - B[i];
    A_B[i] = a_b;
    if (max < a_b)max = a_b;
  }

  vector<int>index(n);
  rep(i, n)index[i] = i;

  sort(index.begin(), index.end(), [&](int i, int j){
    return A_B[i] < A_B[j];
    });

  vector<ll> ans(n);

  //高橋くんが青木くんより持っている数が多い石の種類がなければ無理
  if (A_B[index[n - 1]] <= 0){
    cout << "No";
    return 0;
  }
  else{
    rep(i, n - 1)ans[index[i]] = 1;
    ans[index[n - 1]] = 1e18;
  }
  cout << "Yes" << endl;
  rep(i, n)cout << ans[i] << " ";

  // int border_i = upper_bound(index.begin(), index.end(), 0, [&](int val, int i){
  //   return val < A_B[i];
  //   }) - index.begin();


  // vector<ll>ans(n);
  // ll b_a = 0;
  // rep(i, border_i){
  //   ans[index[i]] = i + 1;
  //   b_a += 1LL * (B[index[i]] - A[index[i]]) * (i + 1);
  // }

  // //b_aが1e18下回っていれば間違いなく行ける.b_aは今のところ正の数のはずなのでマイナスになってたらオーバーフロー
  // if ((b_a >= 0 && b_a >= 1e18) || b_a < 0){
  //   cout << "No";
  //   return 0;
  // }
  // rep(i, n - border_i)ans[index[i + border_i]] = 1e18 - i;

  // cout << "Yes" << endl;
  // rep(i, n)cout << ans[i] << " ";

  // return 0;
}
