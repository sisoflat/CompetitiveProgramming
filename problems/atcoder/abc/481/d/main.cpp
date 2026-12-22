#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;
using mint = modint998244353;
using G = vector<vector<pair<int, ll>>>;

int n, m, s, t;


int main(){
  cin >> n >> m >> s >> t;
  s--; t--;
  G G(n);
  rep(i, m){
    int a, b; cin >> a >> b; a--; b--;
    G[a].emplace_back(b, 1);
  }

  rep(i, n){
    int min = 1e9;
    int id = -1;
    rep(j, G[i].size()){
      if(min > G[i][j].first){
        min = G[i][j].first;
        id = j;
      }
    }
    if(id != -1) G[i][id].second = 0;
  }

  //dist[v] 頂点sから頂点vまでの距離・コスト
  vector<ll> dist(n, 1e18);
  dist[s] = 0;

  //{スタート地点からの距離,現在の頂点}
  using plli = pair<ll, int>;
  priority_queue<plli, vector<plli>, greater<plli>> que;
  que.push({0,s});

  //pre[v] 頂点vへの訪れ元
  vector<int> pre(n, -1);
  pre[s] = -1;

  //Dijkstra法
  while(!que.empty()){
    auto [d, v] = que.top();
    que.pop();
    if(d > dist[v])continue;
    for(auto [nv, cost] : G[v]){
      // コスト計算・更新
      ll nc = d + cost;

      if(nc < dist[nv]){
        dist[nv] = nc;
        que.push({dist[nv],nv});
        pre[nv] = v;
      }
    }
  }

  //経路の復元
  vector<int> path;
  {
    int v = t;
    while(v != -1){
      path.emplace_back(v + 1);
      v = pre[v];
    }
    reverse(path.begin(), path.end());
  }

  if(dist[t] == 1e18)cout << -1;
  else cout << dist[t];

  //cout << "\n";
  //if(dist[t] != 1e18)rep(i, path.size()) cout << path[i] << " ";




  return 0;
}
