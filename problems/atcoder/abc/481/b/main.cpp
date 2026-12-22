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

  int last_a; cin >> last_a;
  int cnt = 0;

  for (int i = 1;i < n;i++){
    int a; cin >> a;
    if (last_a < a){
      if (last_a <= k && k < a)cnt++;
    }
    else if (a <= last_a){
      if (last_a >= k && k > a)cnt++;
    }
    last_a = a;
  }
  if (last_a == k)cnt++;
  cout << cnt;

  return 0;
}
