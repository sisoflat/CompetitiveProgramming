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

inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };

#pragma endregion Template

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////

void solve(){
  int N, M; cin >> N >> M;
  vvi road(N);
  rep(i, M){
    int u, v; cin >> u >> v; --u; --v;
    road[u].emplace_back(v);
    road[v].emplace_back(u);
  }
  int W; cin >> W;
  vs S(N);
  rep(i, N)cin >> S[i];

  vi indeg(N * W);

  //i頂点にj曜日から向かえる頂点はG[W*i+j]
  vvi G(N * W);
  rep(i, N)rep(j, W){
    if(S[i][j] != 'o')continue;

    int nj = (j + 1) % W;

    if(S[i][nj] == 'o'){
      G[W * i + j].emplace_back(W * i + nj);
      indeg[W * i + nj]++;
    }
    for(int nv : road[i]){
      if(S[nv][nj] == 'o'){
        G[W * i + j].emplace_back(W * nv + nj);
        indeg[W * nv + nj]++;
      }
    }

  }
  queue<int> que;
  rep(i, W * N)if(indeg[i] == 0) que.push(i);

  int cnt = 0;
  while(!que.empty()){
    int v = que.front();
    que.pop();
    cnt++;
    for(int nv : G[v]){
      indeg[nv]--;
      if(indeg[nv] == 0)
        que.push(nv);
    }
  }
  if(cnt == N * W)No;
  else Yes;
}

int main(){
  int T; cin >> T;
  rep(ti, T)solve();
  return 0;
}
