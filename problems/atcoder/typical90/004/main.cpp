#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int h, w;
  cin >> h >> w;
  vector<vector<int>> A(h, vector<int>(w));
  rep(i, h)rep(j, w)cin >> A[i][j];
  vector<int>AH(h, 0);
  rep(i, h)rep(j, w)AH[i] += A[i][j];
  vector<int>AW(w, 0);
  rep(i, h)rep(j, w)AW[j] += A[i][j];

  rep(i, h){
    rep(j, w){
      cout << AH[i] + AW[j] - A[i][j] << " ";
    }
    cout << endl;
  }
  return 0;
}
