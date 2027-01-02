#pragma region Signature
/*
username: sisoflat03
environment: https://github.com/sisoflat/CompetitiveProgramming
*/
#pragma endregion Signature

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

#define reps(i, a, n) for(ll i = (a); i < (ll)(n); i++)
#define rep(i, n) reps(i, 0, n)
#define repsr(i, a, n) for(ll i = (ll)(n) - 1; i >= (ll)(a); i--)
#define repr(i, n) repsr(i, 0, n)
#define REP(i, n) reps(i, 1, (n)+1)
#define REPR(i, n) repsr(i,1,(n)+1)
#define all(obj) obj.begin(), obj.end()
#define allr(obj) obj.rbegin(), obj.rend()
#define el '\n'
#define spa " "
#define Yes cout << "Yes" << el
#define No cout << "No" << el
#define YES cout << "YES" << el
#define NO cout << "NO" << el
#define eb emplace_back

const int inf = 1073741823;
const ll infl = 1ll << 60;
const string NUM = "0123456789";
const string ABC = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string abc = "abcdefghijklmnopqrstuvwxyz";
const string BASE_ALP = NUM + ABC;
const vpii move8 = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
const vpii move4 = {{1,0},{0,1},{-1,0},{0,-1}};


// 配列の要素を空白区切りで出力 第二引数をtrueにすると改行区切り
template<typename T> inline void print_vec(const vector<T>& v, bool split_line = false){
  assert(is_integral<T>::value);
  rep(i, v.size()){
    cout << v[i];
    if(split_line || i == v.size() - 1)cout << el;
    else cout << spa;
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
}

//from進数から10進数に
inline ll change_base(const vi& A, int from){
  assert(from >= 2);
  assert(!A.empty());
  ll ret = 0;
  repr(i, A.size()){
    assert(0 <= A[i] && A[i] < from);
    assert(ret <= (LLONG_MAX - A[i]) / from);
    ret = ret * from + A[i];
  }
  return ret;
}
//10進数のnをto進数に
inline vi change_base(ll n, int to){
  assert(to >= 2);
  assert(n >= 0);
  if(n == 0)return {0};
  vi ret;
  while(n != 0){
    int rem = n % to;
    ret.emplace_back(rem);
    n /= to;
  }
  return ret;
}
//from進数からto進数に(下位桁が先頭)
inline vi change_base(const vi& A, int from, int to){
  ll num = change_base(A, from);
  return change_base(num, to);
}
//範列の各桁をbase進数の文字列に
inline string to_base_string(const vi& A, int base = 10){
  assert(2 <= base && base <= 36);
  assert(!A.empty());
  string ret = "";
  repr(i, A.size()){
    assert(0 <= A[i] && A[i] < base);
    ret += BASE_ALP[A[i]];
  }
  return ret;
}
//stringもしくは配列を回文にして返す
template<class T> inline T convert_pal(T A, bool is_odd){
  int pos = (int)A.size() + ((is_odd) ? -2 : -1);
  for(; pos >= 0; pos--){
    auto c = A[pos];
    A.push_back(c);
  }
  return A;
}
//stringもしくは配列が回文になっているか判定する
template<typename T> inline bool is_pal(const T& A){
  return equal(A.begin(), next(A.begin(), A.size() / 2), A.rbegin());
}
inline vi separate_digit(ll n){ return change_base(n, 10); }

inline vi mkidx(int n){ assert(n >= 0); vi idx(n); iota(all(idx), 0); return idx; }

template <class RandomIt>
inline void rotate_disjoint(RandomIt first1, RandomIt last1, RandomIt first2, RandomIt last2){
  auto n1 = last1 - first1; auto n2 = last2 - first2;
  if(n1 <= n2){
    auto mid2 = swap_ranges(first1, last1, first2);
    rotate(first2, mid2, last2);
  }
  else{
    auto mid1 = last1 - n2;
    swap_ranges(mid1, last1, first2);
    rotate(first1, mid1, last1);
  }
}
template <class RandomIt>
inline bool next_combination(RandomIt first, RandomIt mid, RandomIt last){
  if(first == mid || mid == last)
    return false;

  auto left = lower_bound(first, mid, *(last - 1));
  if(left == first){
    rotate(first, mid, last);
    return false;
  }
  --left;
  auto right = upper_bound(mid, last, *left);
  iter_swap(left, right);
  rotate_disjoint(next(left), mid, next(right), last);
  return true;
}

template<typename T>
struct Point{
  T x = 0, y = 0;
  Point operator+(const Point& p) const{ return {x + p.x, y + p.y}; }
  Point operator-(const Point& p) const{ return {x - p.x, y - p.y}; }
  Point operator*(T k) const{ return {x * k, y * k}; }
  Point operator/(T k) const{ return {x / k, y / k}; }
  Point operator-() const{ return {-x, -y}; }

  Point& operator+=(const Point& p){ x += p.x; y += p.y; return *this; }
  Point& operator-=(const Point& p){ x -= p.x; y -= p.y; return *this; }
  Point& operator*=(T k){ x *= k; y *= k; return *this; }
  Point& operator/=(T k){ x /= k; y /= k; return *this; }

  auto operator<=>(const Point&) const = default;

  friend Point operator*(T k, const Point& p){ return p * k; }
  friend istream& operator>>(istream& is, Point& p){ return is >> p.x >> p.y; }
  friend ostream& operator<<(ostream& os, const Point& p){ return os << p.x << ' ' << p.y; }

  T dot(const Point& p) const{ return x * p.x + y * p.y; }
  T cross(const Point& p) const{ return x * p.y - y * p.x; }
  T norm2() const{ return x * x + y * y; }
  ld norm() const{ return hypot((ld)x, (ld)y); }
  T manhattan() const{ return abs(x) + abs(y); }
  Point rot90() const{ return {-y, x}; }// 90度反時計回りに回転（通常の直交座標系）
};
using pti = Point<int>;
using ptll = Point<ll>;
using ptd = Point<ld>;

template<class T = ll>
struct Frac{
  T n, d;
  Frac(T n = 0, T d = 1) : n(n), d(d){ normalize(); }
  void normalize(){
    if(d == 0){ throw invalid_argument("denominator is zero"); }
    if(d < 0){ n = -n; d = -d; }
    T g = gcd(n, d);
    n /= g; d /= g;
  }
  Frac operator+(const Frac& rhs) const{ return Frac(n * rhs.d + rhs.n * d, d * rhs.d); }
  Frac operator-(const Frac& rhs) const{ return Frac(n * rhs.d - rhs.n * d, d * rhs.d); }
  Frac operator*(const Frac& rhs) const{ return Frac(n * rhs.n, d * rhs.d); }
  Frac operator/(const Frac& rhs) const{ return Frac(n * rhs.d, d * rhs.n); }
  Frac operator-() const{ return Frac(-n, d); }

  Frac& operator+=(const Frac& rhs){ return *this = *this + rhs; }
  Frac& operator-=(const Frac& rhs){ return *this = *this - rhs; }
  Frac& operator*=(const Frac& rhs){ return *this = *this * rhs; }
  Frac& operator/=(const Frac& rhs){ return *this = *this / rhs; }

  bool operator==(const Frac& rhs) const{ return n == rhs.n && d == rhs.d; }
  bool operator!=(const Frac& rhs) const{ return !(*this == rhs); }
  bool operator<(const Frac& rhs) const{ return n * rhs.d < rhs.n * d; }
  bool operator>(const Frac& rhs) const{ return rhs < *this; }
  bool operator<=(const Frac& rhs) const{ return !(rhs < *this); }
  bool operator>=(const Frac& rhs) const{ return !(*this < rhs); }
};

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

#pragma endregion Template

#include <atcoder/modint>
using namespace atcoder;
using mint = modint998244353;

//////////////////////////////////////////////////
void solve(){
  int N; cin >> N;
  vll x(N); rep(i, N)cin >> x[i];
  vector<vpii> G(N);
  rep(i, N - 1){
    int u, v, w; cin >> u >> v >> w; u--; v--;
    G[u].eb(v, w); G[v].eb(u, w);
  }

  vi dist(N, -1); dist[0] = 0;
  vi par(N);

  auto dfs = [&](auto dfs, int v, int p)->void{
    for(auto [nv, nc] : G[v]){
      if(nv == p)continue;
      if(dist[nv] != -1)continue;
      dist[nv] = dist[v] + 1;
      par[nv] = v;
      dfs(dfs, nv, v);
    }
    };
  dfs(dfs, 0, -1);
  int v1 = max_element(all(dist)) - dist.begin();

  fill(all(dist), -1); dist[v1] = 0;
  fill(all(par), -1);
  dfs(dfs, v1, -1);
  int v2 = max_element(all(dist)) - dist.begin();

  vi path;
  while(v2 != -1){
    path.eb(v2);
    v2 = par[v2];
  }
  int mid = path[path.size() / 2];

  ll ans = 0;
  fill(all(dist), -1); dist[mid] = 0;
  auto dfs2 = [&](auto dfs2, int v, int p, ll c)->void{
    for(auto [nv, nc] : G[v]){
      if(nv == p)continue;
      if(dist[nv] != -1)continue;
      dfs2(dfs2, nv, v, nc);
    }
    if(p == -1)return;
    ans += c * abs(x[v]);
    x[p] += x[v]; x[v] = 0;
    };

  dfs2(dfs2, mid, -1, 0);
  cout << ans;
  return;
}
void solve2(){
  int N; cin >> N;
  vll x(N); rep(i, N)cin >> x[i];
  vector<vpii> G(N);
  rep(i, N - 1){
    int u, v, w; cin >> u >> v >> w; u--; v--;
    G[u].eb(v, w); G[v].eb(u, w);
  }

  ll ans = 0;
  auto dfs = [&](auto dfs, int v, int p)->void{
    for(auto [nv, c] : G[v]){
      if(nv == p) continue;
      dfs(dfs, nv, v);
      ans += (ll)c * abs(x[nv]);
      x[v] += x[nv];
    }
    };
  dfs(dfs, 0, -1);
  cout << ans;
  return;
}

int main(){
  solve2();
  return 0;
}
