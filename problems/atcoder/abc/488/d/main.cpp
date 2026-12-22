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

#include<atcoder/dsu>
using namespace atcoder;

//////////////////////////////////////////////////

pii get_cycle_v(vi& G, vi& dist, int v){
  dist[v] = 0;
  while(dist[G[v]] == -1){
    dist[G[v]] = dist[v] + 1;
    v = G[v];
  }
  return {v, dist[v] + 1 - dist[G[v]]};
}

void solve(){
  int N; cin >> N;
  vi G(N);
  vvi inG(N);
  dsu d(N);
  rep(i, N){
    cin >> G[i], G[i]--;
    inG[G[i]].emplace_back(i);
    d.merge(i, G[i]);
  }

  ll ans = 0;
  vvi groups = d.groups();
  vi dist(N, -1);
  vi dist_getcycle(N, -1);

  for(vi group : groups){
    auto [start, rsize] = get_cycle_v(G, dist_getcycle, group[0]);
    vi cnt(rsize); //各距離の数
    cnt[0]++;
    dist[start] = 0;
    queue<int> que{{start}};

    while(!que.empty()){
      int v = que.front();
      que.pop();

      for(int nv : inG[v]){
        if(dist[nv] != -1)continue;
        dist[nv] = (dist[v] + 1) % rsize;
        cnt[dist[nv]]++;
        que.emplace(nv);
      }
    }
    rep(i, rsize)
      if(cnt[i] >= 2)
        ans += (ll)cnt[i] * (cnt[i] - 1) / 2;
  }
  cout << ans;

  return;
}
void solve2(){
  int N; cin >> N;
  vi G(N);
  rep(i, N)cin >> G[i], G[i]--;

  int K = ceil(log2(N));
  vvi db(K + 1, vi(N));
  rep(i, N)db[0][i] = G[i];
  rep(i, K)
    rep(j, N)
    db[i + 1][j] = db[i][db[i][j]];

  vi cnt(N);
  rep(i, N)cnt[db[K][i]]++;
  ll ans = 0;
  rep(i, N)if(cnt[i] >= 2)
    ans += (ll)cnt[i] * (cnt[i] - 1) / 2;
  cout << ans;

  return;
}

int main(){
  solve2();
  return 0;
}
