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

inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };

#pragma endregion Template

#include <atcoder/all>
using namespace atcoder;

//////////////////////////////////////////////////

void solve(){
  int N, C; cin >> N >> C; C--;
  vector<vector<char>> S(N, vector<char>(N));
  vector<fenwick_tree<int>> ft(N, fenwick_tree<int>(N));

  rep(i, N){
    string s; cin >> s;
    rep(j, N){
      S[i][j] = s[j];
      if(S[i][j] == '#')ft[j].add(i, 1);
    }
  }

  vvb visited(N, vb(N, false));
  visited[N - 1][C] = true;

  queue<pii> que({{N - 1,C}});
  vpii move = {{-1,-1},{-1,0},{-1,1}};


  while(!que.empty()){
    auto [r, c] = que.front();
    que.pop();

    for(auto [dr, dc] : move){
      int nr = r + dr, nc = c + dc;
      if(isout(S, nr, nc))continue;
      if(visited[nr][nc])continue;
      if(S[nr][nc] == '#'){
        if(ft[nc].sum(nr + 1, N) >= 1)continue;
        else ft[nc].add(nr, -1);
      }
      visited[nr][nc] = true;
      que.push({nr,nc});
    }
  }
  rep(i, N){
    if(visited[0][i])cout << 1;
    else cout << 0;
  }
  cout << el;

  return;

}

int main(){
  int T; cin >> T;
  rep(i, T)solve();
  return 0;
}
