#include <bits/stdc++.h>
//#include <atcoder/all>
using namespace std;
//using namespace atcoder;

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

//////////////////////////////////////////////////

//ベクトルクラス
template<typename T>
struct Vec{
  T x, y;

  Vec() : x(T(0)), y(T(0)){}
  Vec(T x, T y) : x(x), y(y){}

  bool operator==(const Vec<T>& v) const{ return tie(x, y) == tie(v.x, v.y); }
  bool operator!=(const Vec<T>& v) const{ return tie(x, y) != tie(v.x, v.y); }
  Vec<T> operator+(const Vec<T>& v) const{ return Vec<T>{x + v.x, y + v.y}; }
  Vec<T> operator-(const Vec<T>& v) const{ return Vec<T>{x - v.x, y - v.y}; }
  Vec<T> operator*(T k) const{ return Vec<T>(x * k, y * k); }
  Vec<T> operator/(T k) const{ return Vec<T>(x / k, y / k); }

  T manhat(const Vec<T>& v) const{ return abs(x - v.x) + abs(y - v.y); }
  double euclid(const Vec<T>& v) const{ return sqrt(euclid2(v)); }
  T euclid2(const Vec<T>& v) const{ T dx = x - v.x; T dy = y - v.y; return dx * dx + dy * dy; }

  void rot_l_90(){ T nx = -y; T ny = x; x = nx; y = ny; }
  void rot_l_90(const Vec<T>& v){ Vec<T> t = *this - v; t.rot_l_90(); t = t + v; *this = t; }
  void rot_l(double s){ T nx = x * cos(s) - y * sin(s); T ny = x * sin(s) + y * cos(s); x = nx; y = ny; }
  void rot_l(const Vec<T>& v, double s){ Vec<T> t = *this - v; t.rot_l(s); t = t + v; *this = t; }

  T dot(const Vec<T>& v) const{ return x * v.x + y * v.y; }
  T cross(const Vec<T>& b) const{ return x * b.y - y * b.x; }

  friend ostream& operator<<(ostream& os, const Vec<T>& v){ return os << "(" << v.x << "," << v.y << ")"; }
};

void solve(){
  Vec<ll> P, Q, R, S; cin >> P.x >> P.y >> Q.x >> Q.y >> R.x >> R.y >> S.x >> S.y;
  Vec<ll> tmp;
  if(P.x < Q.x){
    tmp = P; P = Q; Q = tmp;
  }
  if(R.x < S.x){
    tmp = R; R = S; S = tmp;
  }
  Vec<ll>P_Q = P - Q, R_S = R - S;

  bool ng = false;
  if(P_Q.cross(R_S) == 0)ng = true;
  if(ng){
    Vec<ld> ldQ(Q.x, Q.y), ldS(S.x, S.y), ldP_Q(P.x - Q.x, P.y - Q.y), ldR_S(R.x - S.x, R.y - S.y);
    Vec<ld> cenPQ = ldQ + ldP_Q / 2, cenRS = ldS + ldR_S / 2;
    if(ldP_Q.dot(cenPQ - cenRS) == 0) ng = false;
  }

  if(ng)No;
  else Yes;
}

int main(){
  int T; cin >> T;
  rep(ti, T)solve();

  return 0;
}
