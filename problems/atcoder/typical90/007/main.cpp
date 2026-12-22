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
  vector<int> A(n);
  rep(i, n)cin >> A[i];
  sort(A.begin(), A.end());

  int q;
  cin >> q;
  rep(i, q){
    int b;
    cin >> b;
    int idx_near = lower_bound(A.begin(), A.end(), b) - A.begin();
    int humando = abs(A[idx_near] - b);
    if (idx_near == 0)cout << humando << '\n';
    else if (humando < abs(A[idx_near - 1] - b))cout << humando << '\n';
    else cout << abs(A[idx_near - 1] - b) << '\n';
  }
  return 0;
}
