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

#define reps(i, a, n) for(int i = a; i < (int)(n); i++)
#define rep(i, n) reps(i, 0, n)
#define repr(i, n) for(int i = (int)n - 1; i >= 0; i--)
#define REP(i, n) reps(i, 1, n+1)
#define REPR(i, n) for(int i = (int)n; i >= 1; i--)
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

#pragma endregion Template

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////
void solve(){
  int N, M; cin >> N >> M;
  set<pii> edges;
  rep(i, M){
    int a, b; cin >> a >> b; a--; b--;
    edges.emplace(min(a, b), max(a, b));
  }

  auto total = [&](set<pii> nedges)->int{
    int sum = 0;
    for(pii edge : edges)if(!nedges.contains(edge))sum++;
    for(pii edge : nedges)if(!edges.contains(edge))sum++;
    return sum;
    };

  set<int> ring_st;
  reps(i, 3, 5)
    if(N - i >= 3 && !ring_st.contains(N - i))ring_st.emplace(i);
  ring_st.emplace(N);

  int m = inf;
  for(int r : ring_st){
    vi idx = mkidx(N);
    do{
      set<pii>nedges;
      vi idx1(r); copy(idx.begin(), idx.begin() + r, idx1.begin());

      rep(i, r - 1)nedges.emplace(min(idx1[i], idx1[i + 1]), max(idx1[i], idx1[i + 1]));
      nedges.emplace(min(idx1[0], idx1[r - 1]), max(idx1[0], idx1[r - 1]));

      if(N - r >= 3){
        vi idx2(N - r); copy(idx.begin() + r, idx.end(), idx2.begin());

        rep(i, N - r - 1)nedges.emplace(min(idx2[i], idx2[i + 1]), max(idx2[i], idx2[i + 1]));
        nedges.emplace(min(idx2[0], idx2[N - r - 1]), max(idx2[0], idx2[N - r - 1]));
      }
      chmin(m, total(nedges));

    } while(next_permutation(all(idx)));
  }
  cout << m;
  return;
}
void solve2(){
  int N, M; cin >> N >> M;
  vvb adj(N, vb(N));
  rep(i, M){
    int a, b; cin >> a >> b; a--; b--;
    adj[a][b] = true;
    adj[b][a] = true;
  }

  int m = inf;
  reps(r, 3, N + 1){
    if(0 < N - r && N - r < 3)continue;
    if(N - r != 0 && N - r > r) continue;

    vi idx = mkidx(N);
    do{
      auto count_cycle = [&](int pos, int len)->int{
        int sum = 0;
        rep(i, len){
          int u = idx[pos + i];
          int v = idx[pos + ((i + 1) % len)];
          if(adj[u][v])sum++;
        }
        return sum;
        };
      int common = count_cycle(0, r);
      if(N - r >= 3)common += count_cycle(r, N - r);

      chmin(m, M + N - 2 * common);
    } while(next_permutation(all(idx)));
  }
  cout << m;
}

int main(){
  solve2();
  return 0;
}
