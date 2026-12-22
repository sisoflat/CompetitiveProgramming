#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

int n, k;
vector<vector<int>> ans;

void dfs(int rem, vector<int> seq){
  int i = n - seq.size();
  if (i == 1){
    seq.push_back(rem);
    reverse(seq.begin(), seq.end());
    ans.emplace_back(seq);
    return;
  }
  else{
    seq.push_back(0);
    while (rem >= 0){
      dfs(rem, seq);
      rem -= i;
      seq.back()++;
    }
  }
}

int main(){
  cin >> n >> k;
  dfs(k, {});
  sort(ans.begin(), ans.end());
  for (auto a : ans){
    rep(i, n)cout << a[i] << " ";
    cout << '\n';
  }


  return 0;
}
