#pragma region Tempate
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using vvll = vector<vll>;
using vs = vector<string>;
using vc = vector<char>;
using vvc = vector<vc>;
using vb = vector<bool>;
using vvb = vector<vb>;
using pii = pair<int, int>;
using vpii = vector<pii>;
using pll = pair<ll, ll>;
using vpll = vector<pll>;

#define reps(i, a, n) for(int i = a; i < (int)(n); i++)
#define rep(i, n) reps(i, 0, n)
#define repr(i, n) for(int i = n - 1; i >= 0; i--)
#define REP(i, n) reps(i, 1, n+1)
#define REPR(i, n) for(int i = n; i >= 1; i--)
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
const vpii move8 = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
const vpii move4 = {{1,0},{0,1},{-1,0},{0,-1}};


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
inline void print_ld(ld x, int precision = 10){ printf("%.*Lf\n", precision, x); return; }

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
template<typename T>inline bool isout(const vector<vector<T>>& A, int i, int j){
  return (i < 0 || (int)A.size() <= i || j < 0 || (int)A[i].size() <= j);
};
template<typename T>inline vi separate_digit(T a){
  vi ret;
  while(a != 0){
    ret.emplace_back(a % 10);
    a /= 10;
  }
  return ret;
};

inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };

#pragma endregion Template

#include <atcoder/dsu>
using namespace atcoder;

//////////////////////////////////////////////////

void solve(){
  int N; cin >> N;
  vvi G(N);
  rep(i, N - 1){
    int a, b; cin >> a >> b; a--; b--;
    G[a].emplace_back(b);
    G[b].emplace_back(a);
  }

  vi dist(N);
  vi parent(N);
  vi src(N);
  auto dfs = [&](auto dfs, int v, int p, int s) -> void{
    for(int nv : G[v]){
      if(nv == p)continue;
      dist[nv] = dist[v] + 1;
      parent[nv] = v;
      src[nv] = (s == -1) ? nv : s;
      dfs(dfs, nv, v, src[nv]);
    }
    };
  dfs(dfs, 0, -1, -1);
  int v1 = max_element(all(dist)) - dist.begin();
  fill(all(dist), 0); fill(all(parent), 0); parent[v1] = -1;
  dfs(dfs, v1, -1, -1);
  int v2 = max_element(all(dist)) - dist.begin();

  vi path;
  while(v2 != -1){
    path.emplace_back(v2);
    v2 = parent[v2];
  }

  int mid = path[path.size() / 2];
  if(path.size() % 2 == 0){
    N++; dist.resize(N); parent.resize(N); src.resize(N);
    G.resize(N);
    mid = N - 1;
    int vl = path[path.size() / 2 - 1], vr = path[path.size() / 2];
    G[N - 1].emplace_back(vl); G[vl].emplace_back(N - 1);
    G[N - 1].emplace_back(vr); G[vr].emplace_back(N - 1);
    G[vl].erase(find(all(G[vl]), vr)); G[vr].erase(find(all(G[vr]), vl));
  }
  fill(all(dist), 0); fill(all(src), -1);
  dfs(dfs, mid, -1, -1);

  map<int, pii> mp; //mp[src] = {dist, max_v}
  rep(i, N)
    if(mp[src[i]].first <= dist[i])mp[src[i]] = {dist[i],i};

  vector<pair<pii, int>> top2; // {{dist,max_v},src}
  for(auto [src, val] : mp){
    auto [d, v] = val;
    top2.emplace_back(val, src);
    sort(all(top2), greater<pair<pii, int>>());
    if(top2.size() == 3)top2.erase(top2.end() - 1);
  }

  rep(i, N){
    if(path.size() % 2 == 0 && i == N - 1)continue;
    int max_v = top2[0].first.second;
    if(top2[0].second == src[i])max_v = top2[1].first.second;
    cout << max_v + 1 << el;
  }

  return;
}

int main(){
  solve();
  return 0;
}
