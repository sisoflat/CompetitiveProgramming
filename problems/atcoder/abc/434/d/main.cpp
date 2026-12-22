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
using vcc = vector<char>;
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
const int NUM = 2000;

int main(){
  int N; cin >> N;
  vi U(N), D(N), L(N), R(N);
  rep(i, N){
    cin >> U[i] >> D[i] >> L[i] >> R[i];
    U[i]--; L[i]--;
  }
  vvi G_cnt(NUM + 1, vi(NUM + 1));
  vvll G_id(NUM + 1, vll(NUM + 1));

  rep(i, N){
    G_cnt[U[i]][L[i]]++;
    G_cnt[D[i]][L[i]]--;
    G_cnt[U[i]][R[i]]--;
    G_cnt[D[i]][R[i]]++;

    G_id[U[i]][L[i]] += i;
    G_id[D[i]][L[i]] -= i;
    G_id[U[i]][R[i]] -= i;
    G_id[D[i]][R[i]] += i;
  }
  rep(i, NUM){
    rep(j, NUM){
      G_cnt[i + 1][j] += G_cnt[i][j];
      G_id[i + 1][j] += G_id[i][j];
    }
  }
  rep(i, NUM){
    rep(j, NUM){
      G_cnt[i][j + 1] += G_cnt[i][j];
      G_id[i][j + 1] += G_id[i][j];
    }
  }
  vi cnt(N);
  int cnt0 = 0;
  rep(i, NUM){
    rep(j, NUM){
      if(G_cnt[i][j] == 0)cnt0++;
      else if(G_cnt[i][j] == 1)cnt[G_id[i][j]]++;
    }
  }
  rep(i, N)cout << cnt0 + cnt[i] << el;
  return 0;
}
