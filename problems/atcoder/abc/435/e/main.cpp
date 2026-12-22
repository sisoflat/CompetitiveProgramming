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

#include <atcoder/lazysegtree>
using namespace atcoder;

//////////////////////////////////////////////////

struct S{
  int sum, size;
};
using F = bool;

S op(S a, S b){
  return {a.sum + b.sum, a.size + b.size};
}
S e(){ return {0,0}; }
S mapping(F f, S s){
  if(f)return {0, s.size};
  else return {s.sum, s.size};
}
F composition(F f, F g){
  return f || g;
}
F id(){ return false; }

int main(){
  int N, Q; cin >> N >> Q;
  vi L(Q), R(Q);
  vi pt; pt.emplace_back(0); pt.emplace_back(N);
  rep(qi, Q){
    int l, r; cin >> L[qi] >> R[qi]; L[qi]--;
    pt.emplace_back(L[qi]);
    pt.emplace_back(R[qi]);
  }

  sort(all(pt));
  pt.erase(unique(all(pt)), pt.end());

  vector<S> dat;
  rep(i, pt.size() - 1){
    int range = pt[i + 1] - pt[i];
    dat.emplace_back(range, range);
  }

  lazy_segtree<S, op, e, F, mapping, composition, id> lseg(dat);
  rep(i, Q){
    int li = lower_bound(all(pt), L[i]) - pt.begin();
    int ri = lower_bound(all(pt), R[i]) - pt.begin();
    lseg.apply(li, ri, true);
    cout << lseg.all_prod().sum << el;
  }

  return 0;
}
