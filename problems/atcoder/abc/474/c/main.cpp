#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int main(){
  int n, q;
  cin >> n >> q;
  vector<int>p(n);
  rep(i, n)cin >> p[i];
  vector<int> A(q);
  deque<int> AQ;
  set<int> A_set;
  rep(i, q)cin >> A[i];
  for (int i = q - 1;i >= 0;i--){
    if (!A_set.contains(A[i])){
      AQ.emplace_front(A[i]);
    }
    A_set.emplace(A[i]);
  }
  for (int i = 0;i < n;i++){
    if (!A_set.contains(p[i]))cout << p[i] << " ";
  }
  rep(i, (int)AQ.size())cout << AQ[i] << " ";
  return 0;
}
