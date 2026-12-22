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

  if (n % 2 == 1)return 0;

  for (int bit = 0;bit < (1 << n);bit++){
    int cnt = 0;

    int ok = true;
    for (int i = n - 1;i >= 0;i--){
      if ((bit >> i) & 1)cnt--;
      else cnt++;
      if (cnt < 0){
        ok = false;
        break;
      }
    }
    if (cnt != 0)ok = false;
    if (!ok)continue;

    for (int i = n - 1;i >= 0;i--){
      if ((bit >> i) & 1)cout << ")";
      else cout << "(";
    }
    cout << endl;
  }

  return 0;
}
