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
  int N, Q; cin >> N >> Q;
  vpii XY(N);
  vi idx_b, idx_u;
  set<int> s_b, s_u;
  rep(i, N){
    int x, y; cin >> x >> y;
    XY[i] = {x,y};
    if(y < 0 || (x > 0 && y == 0))idx_b.emplace_back(i), s_b.emplace(i);
    else idx_u.emplace_back(i), s_u.emplace(i);
  }

  auto cross = [&](pii a, pii b){
    return (ll)a.second * b.first - (ll)a.first * b.second;
    };
  auto cmp = [&](int a, int b){
    return (cross(XY[a], XY[b]) > 0);
    };

  //時計回り順にidをソート
  sort(all(idx_b), cmp);
  sort(all(idx_u), cmp);

  //0度から時計回り順に見た時のaの角度以上になる最初のid
  auto lb_hole_idx = [&](int a){
    if(s_b.contains(a))
      return lower_bound(all(idx_b), a, cmp) - idx_b.begin();
    else
      return idx_b.size() + lower_bound(all(idx_u), a, cmp) - idx_u.begin();
    };
  //0度から時計回り順に見た時のaの角度より大きい最初のid
  auto ub_hole_idx = [&](int a){
    if(s_b.contains(a))
      return upper_bound(all(idx_b), a, cmp) - idx_b.begin();
    else
      return idx_b.size() + upper_bound(all(idx_u), a, cmp) - idx_u.begin();
    };

  rep(qi, Q){
    int a, b; cin >> a >> b; a--; b--;
    int sum = 0;

    int id_a = lb_hole_idx(a);
    int id_b = ub_hole_idx(b);
    if(id_b > id_a)sum = id_b - id_a;
    else sum = N - id_a + id_b;
    cout << sum << el;

  }

  return 0;
}
