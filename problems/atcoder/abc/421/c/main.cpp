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

#include <atcoder/all>
using namespace atcoder;

//////////////////////////////////////////////////
ll get_inverion(vi& A){
  int N = A.size();
  ll cnt = 0;
  fenwick_tree<int> fw(N);
  rep(i, N){
    cnt += fw.sum(A[i] + 1, N);
    fw.add(A[i], 1);
  }
  return cnt;
}
void solve(){
  int N; cin >> N;
  string S; cin >> S;

  int ai = 0, bi = 0;
  vi A(2 * N), B(2 * N);
  rep(i, 2 * N){
    if(S[i] == 'A')A[i] = 2 * ai, B[i] = 2 * ai + 1, ai++;
    if(S[i] == 'B')A[i] = 2 * bi + 1, B[i] = 2 * bi, bi++;
  }

  ll ans = min(get_inverion(A), get_inverion(B));
  cout << ans;

  return;
}
void solve2(){
  int N; cin >> N;
  string S; cin >> S;

  int na = 0;
  vi posA;
  rep(i, 2 * N)if(S[i] == 'A')posA.emplace_back(i);

  ll tmp = 0;
  rep(i, N)
    tmp += abs(posA[i] - (i * 2));
  ll ans = tmp;
  tmp = 0;
  rep(i, N)
    tmp += abs(posA[i] - (i * 2 + 1));
  ans = min(ans, tmp);

  cout << ans;
}

int main(){
  solve2();
  return 0;
}
