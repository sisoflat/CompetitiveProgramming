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
  pll Pt, Pa; cin >> Pt.first >> Pt.second >> Pa.first >> Pa.second;
  ll N, M, L; cin >> N >> M >> L;
  vc Dirt(M), Dira(L);
  vi Distt(M), Dista(L);
  rep(i, M)cin >> Dirt[i] >> Distt[i];
  rep(i, L)cin >> Dira[i] >> Dista[i];
  stack<pii> stt, sta;
  repr(i, M)stt.emplace(Dirt[i], Distt[i]);
  repr(i, L)sta.emplace(Dira[i], Dista[i]);

  map<char, pii> mp = {{'D',{1,0}},{'U',{-1,0}},{'R',{0,1}},{'L',{0,-1}}};

  ll ans = 0;
  while(!stt.empty() || !sta.empty()){
    //移動距離が同じになるようにする
    auto [dirt, distt] = stt.top(); stt.pop();
    auto [dira, dista] = sta.top(); sta.pop();
    if(distt != dista){
      if(distt < dista) sta.emplace(dira, dista - distt);
      else stt.emplace(dirt, distt - dista);
    }
    int dist = min(distt, dista);

    //同じ位置から同じ方向へ進んだ場合
    if(dirt == dira){
      if(Pt == Pa)ans += dist;
    }
    else{
      //相対移動座標
      pii R = {mp[dirt].first - mp[dira].first, mp[dirt].second - mp[dira].second};

      pll Pa_Pt = {Pa.first - Pt.first, Pa.second - Pt.second};
      ll n;
      if(R.first != 0)n = Pa_Pt.first / R.first;
      else n = Pa_Pt.second / R.second;

      if(n * R.first == Pa_Pt.first && n * R.second == Pa_Pt.second){
        if(1 <= n && n <= dist) ans++;
      }
    }
    Pt = {Pt.first + dist * mp[dirt].first, Pt.second + dist * mp[dirt].second};
    Pa = {Pa.first + dist * mp[dira].first, Pa.second + dist * mp[dira].second};
  }
  cout << ans;
  return;
}
void solve2(){
  ptll Pt, Pa; cin >> Pt >> Pa;
  ll N, M, L; cin >> N >> M >> L;
  map<char, ptll> mp = {{'D',{1,0}},{'U',{-1,0}},{'R',{0,1}},{'L',{0,-1}}};
  vector<ptll> dirt(M), dira(L);
  vi distt(M), dista(L);
  rep(i, M){
    char c; cin >> c >> distt[i];
    dirt[i] = mp[c];
  }
  rep(i, L){
    char c; cin >> c >> dista[i];
    dira[i] = mp[c];
  }

  ll ans = 0;
  int i = 0, j = 0;
  ptll P = Pa - Pt;
  while(i < M && j < L){
    int dist = min(distt[i], dista[j]);
    ptll dir = dira[j] - dirt[i];

    distt[i] -= dist; dista[j] -= dist;
    if(distt[i] == 0)i++;
    if(dista[j] == 0)j++;

    if(dir == ptll(0, 0)){
      if(P == ptll(0, 0))ans += dist;
    }
    else{
      ll n;
      if(dir.x != 0)n = -P.x / dir.x;
      else n = -P.y / dir.y;
      if(n * dir + P == ptll(0, 0) && n >= 1 && dist >= n)ans++;
    }
    P += dist * dir;
  }
  cout << ans;
  return;
}
int main(){
  solve2();
  return 0;
}
