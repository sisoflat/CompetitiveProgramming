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

//////////////////////////////////////////////////


int main(){
  int N; cin >> N;
  vvi g(N);
  rep(i, N - 1){
    int u, v; cin >> u >> v; u--; v--;
    g[u].emplace_back(v);
    g[v].emplace_back(u);
  }
  vi C(N);
  vvi color(N); set<int> color_set;
  rep(i, N){
    cin >> C[i]; C[i]--;
    color[C[i]].emplace_back(i);
    color_set.emplace(C[i]);
  }

  vi dist(N);
  vi preb(N);
  auto dfs1 = [&](auto dfs1, int v, int p)->void{
    for(int nv : g[v]){
      if(nv != p){
        dist[nv] = dist[v] + 1;
        preb[nv] = v;
        dfs1(dfs1, nv, v);
      }
    }
    };

  //木の直径となるパスを求める
  dfs1(dfs1, 0, -1);
  int deep_v = max_element(all(dist)) - dist.begin();

  dist.assign(N, 0); preb.assign(N, -1);
  dfs1(dfs1, deep_v, -1);

  vi dia_path;
  {
    int v = max_element(all(dist)) - dist.begin();
    while(v != -1){
      dia_path.emplace_back(v);
      v = preb[v];
    }
  }

  //木の中点を求める。直径が偶数の場合新しく木の中点Nを用意する
  int center = dia_path[dia_path.size() / 2];
  if(dia_path.size() % 2 == 0){
    N++; g.emplace_back(); dist.emplace_back(0);
    int mid = dia_path.size() / 2;
    center = N - 1;
    dia_path.insert(dia_path.begin() + mid, N);
    int a = dia_path[mid - 1], b = dia_path[mid + 1];

    g[a].erase(find(all(g[a]), b)); g[b].erase(find(all(g[b]), a));
    g[center].emplace_back(a); g[a].emplace_back(N - 1);
    g[center].emplace_back(b); g[b].emplace_back(N - 1);
  }


  //中点からつながるどの頂点から来たかを記録する
  vi dir(N, -1);
  auto dfs2 = [&](auto dfs2, int v, int p)->void{
    for(int nv : g[v]){
      if(nv != p){
        dist[nv] = dist[v] + 1;
        if(v == center)dir[nv] = nv;
        else dir[nv] = dir[v];
        dfs2(dfs2, nv, v);
      }
    }
    };

  dist.assign(N, 0);
  dfs2(dfs2, center, -1);

  ll ans = 0;
  int max_depth = ranges::max(dist);
  //同じ色で塗られた頂点の中で、中点からの距離が最も深いものを、中点からつながるどの頂点からきたかごとに集計する
  for(auto ci = color_set.begin(); ci != color_set.end(); ci++){
    map<int, int> dv_cnt;
    for(int v : color[*ci]) if(dist[v] == max_depth){
      dv_cnt[dir[v]]++;
    }
    //異なる頂点から来たものグループ同士で、1頂点ずつ選び取れるペアのパターン
    ll sum = 0; vll pow2;
    for(auto [_, cnt] : dv_cnt){
      sum += (ll)cnt;
      pow2.emplace_back((ll)cnt * cnt);
    }
    ll sum_pow2 = 0;
    rep(i, pow2.size())sum_pow2 += (ll)pow2[i];
    ans += (sum * sum - sum_pow2) / 2;
  }

  cout << ans;

  return 0;
}
