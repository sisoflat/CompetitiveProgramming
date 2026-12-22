#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int t;
  cin >> t;
  rep(ti, t){
    int n;
    cin >> n;
    vector<ll>A(n), B(n), A_B(n);
    rep(i, n){
      cin >> A[i] >> B[i];
      A_B[i] = A[i] - B[i];
    }

    vector<int>Index_a_b(n);
    rep(i, n)Index_a_b[i] = i;


    sort(Index_a_b.begin(), Index_a_b.end(), [&](int i, int j){
      return A_B[i] < A_B[j];
      });

    int min_a_i = 0;
    rep(i, n) if (A[min_a_i] > A[i])min_a_i = i;

    ll ans = 0;
    int border_i = (n - 1) / 2 + 1;

    for (int i = border_i;i < n;i++){
      ans += B[Index_a_b[i]];
    }
    for (int i = 0;i < border_i;i++){
      ans += A[Index_a_b[i]];
    }
    for (int i = border_i - 1;i >= 0;i--){
      if (n % 2 == 1 && i == border_i - 1){
        if (A[min_a_i] >= A_B[Index_a_b[i]])break;
        ans += (A[min_a_i] - A_B[Index_a_b[i]]);
      }
      else{
        if (A[min_a_i] * 2 >= A_B[Index_a_b[i]])break;
        ans += (A[min_a_i] * 2 - A_B[Index_a_b[i]]);
      }


    }
    cout << ans << endl;

  }
  return 0;
}
