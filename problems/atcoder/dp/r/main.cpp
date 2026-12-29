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

#include <atcoder/modint>
using namespace atcoder;
using mint = modint1000000007;
//////////////////////////////////////////////////

template <class T>
struct Mat{
  int h, w;
  vector<vector<T>> a;

  Mat(int h, int w, T val = T{}) : h(h), w(w), a(h, vector<T>(w, val)){}
  Mat(const vector<vector<T>>& a) : h(a.size()), w(a.empty() ? 0 : a[0].size()), a(a){}
  Mat(int n, T val = T{}) : h(n), w(n), a(n, vector<T>(n, val)){}

  vector<T>& operator[](int i){ return a[i]; }
  const vector<T>& operator[](int i) const{ return a[i]; }

  static Mat identity(int n){
    Mat res(n, n);
    rep(i, n)res[i][i] = T(1);
    return res;
  }

  Mat operator+(const Mat& B) const{
    assert(h == B.h && w == B.w);
    Mat C(h, w);
    rep(i, h)rep(j, w)C[i][j] = a[i][j] + B[i][j];
    return C;
  }

  Mat operator-(const Mat& B) const{
    assert(h == B.h && w == B.w);
    Mat C(h, w);
    rep(i, h)rep(j, w)C[i][j] = a[i][j] - B[i][j];
    return C;
  }

  Mat operator*(const Mat& B) const{
    assert(w == B.h);
    Mat C(h, B.w);
    rep(i, h)rep(k, w)rep(j, B.w)C[i][j] += a[i][k] * B[k][j];
    return C;
  }

  Mat pow(long long k) const{
    assert(h == w && k >= 0);
    Mat A = *this;
    Mat res = identity(h);
    while(k > 0){
      if(k & 1) res = res * A;
      A = A * A;
      k >>= 1;
    }
    return res;
  }

  Mat transpose() const{
    Mat res(w, h);
    rep(i, h)rep(j, w)res[j][i] = a[i][j];
    return res;
  }
};

int main(){
  ll N, K; cin >> N >> K;
  vvi adj(N, vi(N));
  rep(i, N)rep(j, N)cin >> adj[i][j];

  Mat<mint> mat(N);
  rep(i, N)rep(j, N)mat[i][j] = adj[i][j];

  Mat res = mat.pow(K);
  mint ans = 0;
  rep(i, N)rep(j, N)ans += res[i][j];
  cout << ans.val();

  return 0;
}
