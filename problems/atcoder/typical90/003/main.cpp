#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

using Graph = vector<vector<int>>;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;

//頂点sからの距離を返す
vector<int> dfs(const Graph& G, int s){
  vector<int> dist(G.size(), -1);
  dist[s] = 0;
  stack<int> st({ s });
  while (!st.empty()){
    int v = st.top();
    st.pop();
    for (auto nv : G[v]){
      if (dist[nv] == -1){
        dist[nv] = dist[v] + 1;
        st.push(nv);
      }
    }
  }
  return dist;
}

int main(){
  int n;
  cin >> n;
  Graph G(n);

  for (int i = 0;i < n - 1;i++){
    int a, b;
    cin >> a >> b;
    a--;b--;
    G[a].emplace_back(b);
    G[b].emplace_back(a);
  }

  vector<int> dist = dfs(G, 0);

  int max = 0; int max_v = 0;
  rep(i, n)if (max < dist[i]){
    max = dist[i];
    max_v = i;
  }

  dist = dfs(G, max_v);

  max = 0;
  rep(i, n)if (max < dist[i]) max = dist[i];

  cout << max + 1;


  return 0;
}
