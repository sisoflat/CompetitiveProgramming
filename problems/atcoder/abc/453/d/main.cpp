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

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////

int main(){
  int H, W; cin >> H >> W;

  struct mass{
    int r, c, dir;
  };
  queue<mass> que;
  vector<vvb> visited(H, vvb(W, vb(4, false)));
  vector<vector<vector<mass>>> par(H, vector<vector<mass>>(W, vector<mass>(4, {-2,-2,0})));

  vector<vector<char>> S(H, vector<char>(W));
  pii goal;
  rep(i, H){
    string s; cin >> s;
    rep(j, W){
      S[i][j] = s[j];
      rep(k, 4){
        if(S[i][j] == 'S'){
          visited[i][j][k] = true;
          par[i][j][k] = {-1,-1,0};
          que.push({i,j,k});
        }
        else if(S[i][j] == 'G')
          goal = {i,j};
      }
    }
  }

  mass fin = {-1,-1,-1};
  while(!que.empty()){
    auto [r, c, d] = que.front();
    que.pop();
    if(make_pair(r, c) == goal){
      fin = {r,c,d};
      break;
    }

    rep(nd, 4){
      int nr = r + move4[nd].first, nc = c + move4[nd].second;
      if(isout(S, nr, nc))continue;
      if(visited[nr][nc][nd]) continue;
      if(S[nr][nc] == '#')continue;
      if(S[r][c] == 'o' && d != nd)continue;
      if(S[r][c] == 'x' && d == nd)continue;

      visited[nr][nc][nd] = true;
      par[nr][nc][nd] = {r,c,d};
      que.push({nr,nc,nd});
    }
  }

  mass pos = fin;
  if(fin.r != -1){
    Yes;

    string ans;
    vector<char> dir = {'D','R','U','L'};
    while(!(pos.r == -1 && pos.c == -1)){
      mass npos = par[pos.r][pos.c][pos.dir];
      ans += dir[pos.dir];
      pos = npos;
    }
    ans = ans.substr(0, ans.size() - 1);
    reverse(all(ans));
    cout << ans;
  }
  else No;

  return 0;
}
