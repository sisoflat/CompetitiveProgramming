#include <bits/stdc++.h>
//#include <atcoder/all>
using namespace std;
//using namespace atcoder;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using vvll = vector<vll>;
using vs = vector<string>;
using pii = pair<int, int>;
using vpii = vector<pii>;
using pll = pair<ll, ll>;
using vpll = vector<pll>;

#define reps(i, a, n) for(int i = a; i < (int)(n); i++)
#define rep(i, n) reps(i, 0, n)
#define repr(i, n) for(int i = n - 1; i >= 0; i--)
#define all(obj) obj.begin(), obj.end()
#define allr(obj) obj.rbegin(), obj.rend()
#define el '\n'
#define spa " "
#define Yes cout << "Yes" << el
#define No cout << "No" << el
#define YES cout << "YES" << el
#define NO cout << "NO" << el

const int inf = 1073741823;
const ll infl = 1ll << 60;
const string ABC = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string abc = "abcdefghijklmnopqrstuvwxyz";

// 配列の要素を空白区切りで出力 第二引数をtrueにすると改行区切り
template<typename T> inline void print_vec(const vector<T>& v, bool split_line = false){
  if(v.empty()){
    return;
  }
  constexpr bool isValue = is_integral<T>::value;
  for(int i = 0; i < (int)v.size(); i++){
    if constexpr(isValue){
      cout << v[i] << " \n"[split_line || i + 1 == (int)v.size()];
    }
    else cout << v[i] << " \n"[split_line || i + 1 == (int)v.size()];
  }
}

template<typename T1, typename T2> inline bool chmax(T1& a, T2 b){
  bool compare = a < b;
  if(compare) a = b;
  return compare;
}
template<typename T1, typename T2> inline bool chmin(T1& a, T2 b){
  bool compare = a > b;
  if(compare) a = b;
  return compare;
}
inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };


//////////////////////////////////////////////////


int main(){
  int N, M, Y; cin >> N >> M >> Y;
  vector<vector<pii>> G(N + 2);
  rep(i, M){
    int u, v, t; cin >> u >> v >> t; u--; v--;
    G[u].emplace_back(v, t);
    G[v].emplace_back(u, t);
  }
  vi X(N);
  rep(i, N)cin >> X[i];

  rep(i, N){
    G[i].emplace_back(N, X[i]);
    G[N + 1].emplace_back(i, X[i]);
  }
  G[N].emplace_back(N + 1, Y);

  //dist[v] 頂点sから頂点vまでの距離・コスト
  vector<ll> dist(N + 2, 1e18);
  dist[0] = 0;

  //{スタート地点からの距離,現在の頂点}
  using plli = pair<ll, int>;
  priority_queue<plli, vector<plli>, greater<plli>> que;
  que.push({0,0});

  //pre[v] 頂点vへの訪れ元
  vector<int> pre(N + 2, -1);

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
  reps(i, 1, N)cout << dist[i] << spa;

  return 0;
}
