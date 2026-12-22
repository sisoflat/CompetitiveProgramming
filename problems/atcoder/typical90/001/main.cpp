#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int n, k, l;
  cin >> n;
  vector<int> A(n + 2);
  cin >> l;
  A[n + 1] = l;
  cin >> k;
  A[0] = 0;
  rep(i, n)cin >> A[i + 1];

  auto check = [&](int x){
    int last_pos = 0, cnt = 0;
    for (int i = 1; i <= n; i++){
      if (A[i] - last_pos >= x){
        cnt++;
        last_pos = A[i];
      }
    }
    if (l - last_pos >= x)cnt++;
    return cnt >= k + 1;
    };

  {
    int left = 1, right = l + 1, mid;
    while (left + 1 < right){
      mid = (left + right) / 2;
      if (check(mid))left = mid;
      else right = mid;
    }
    cout << left;
  }

  return 0;
}
