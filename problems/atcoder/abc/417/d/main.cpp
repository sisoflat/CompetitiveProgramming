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

template<typename T>
struct Point{
  T x = 0, y = 0;

  Point operator+(const Point& p) const{
    return {x + p.x, y + p.y};
  }
  Point operator-(const Point& p) const{
    return {x - p.x, y - p.y};
  }
  Point operator*(T k) const{
    return {x * k, y * k};
  }
  Point operator/(T k) const{
    return {x / k, y / k};
  }
  Point operator-() const{
    return {-x, -y};
  }

  Point& operator+=(const Point& p){
    x += p.x; y += p.y;
    return *this;
  }
  Point& operator-=(const Point& p){
    x -= p.x; y -= p.y;
    return *this;
  }
  Point& operator*=(T k){
    x *= k; y *= k;
    return *this;
  }
  Point& operator/=(T k){
    x /= k; y /= k;
    return *this;
  }

  auto operator<=>(const Point&) const = default;

  friend Point operator*(T k, const Point& p){
    return p * k;
  }
  friend istream& operator>>(istream& is, Point& p){
    return is >> p.x >> p.y;
  }
  friend ostream& operator<<(ostream& os, const Point& p){
    return os << p.x << ' ' << p.y;
  }

  T dot(const Point& p) const{
    return x * p.x + y * p.y;
  }
  T cross(const Point& p) const{
    return x * p.y - y * p.x;
  }
  T norm2() const{
    return x * x + y * y;
  }
  ld norm() const{
    return hypot((ld)x, (ld)y);
  }
  T manhattan() const{
    return abs(x) + abs(y);
  }
  // 90度反時計回りに回転（通常の直交座標系）
  Point rot90() const{
    return {-y, x};
  }
};

using pti = Point<int>;
using ptll = Point<ll>;
using ptd = Point<ld>;

#pragma endregion Template

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////
void solve(){
  int N; cin >> N;
  vi P(N), A(N), B(N); rep(i, N)cin >> P[i] >> A[i] >> B[i];

  int m = 1001;
  vvi dp(N, vi(m));
  rep(i, m)dp[N - 1][i] = (P[N - 1] >= i) ? i + A[N - 1] : max(0, i - B[N - 1]);

  repr(i, N - 1){
    rep(j, m){
      dp[i][j] = (P[i] >= j)
        ? dp[i + 1][j + A[i]] : dp[i + 1][max(0, j - B[i])];
    }
  }

  vi SB(N + 1);
  rep(i, N)SB[i + 1] = SB[i] + B[i];

  int Q; cin >> Q;
  rep(qi, Q){
    int x; cin >> x;

    if(x < m)cout << dp[0][x] << el;
    else{
      int sbi = lower_bound(all(SB), x - (m - 1)) - SB.begin();
      if(sbi < N){
        cout << dp[sbi][x - SB[sbi]] << el;
      }
      else{
        cout << x - SB[N] << el;
      }
    }
  }
  return;
}

int main(){
  solve();
  return 0;
}
