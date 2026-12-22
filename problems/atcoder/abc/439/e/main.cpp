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

#include <atcoder/segtree>
using namespace atcoder;

//////////////////////////////////////////////////

template<typename T = int>
struct CC{
  bool initialized;
  vector<T> xs;
  CC() : initialized(false){}
  void add(T x){ xs.push_back(x); }
  void init(){
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    initialized = true;
  }
  int operator()(T x){
    if(!initialized) init();
    return upper_bound(xs.begin(), xs.end(), x) - xs.begin() - 1;
  }
  T operator[](int i){
    if(!initialized) init();
    return xs[i];
  }
  int size(){
    if(!initialized) init();
    return xs.size();
  }
};

//dp[i][j] i列目まで見た時に最後に選んだ数字のインデックスがjであった時の最長の長さ
//O(N^2)
vi get_LIS1(vi& A){
  int N = A.size();
  vvi dp(N + 1, vi(N));
  vi prev(N, -1);
  rep(i, N){
    rep(j, N){
      //今見ている要素を選ぶ場合
      if(j < i && A[i] > A[j] && dp[i + 1][i] < dp[i][j] + 1){
        dp[i + 1][i] = dp[i][j] + 1;
        prev[i] = j;
      }
      //選ばない場合
      chmax(dp[i + 1][j], dp[i][j]);
    }
  }

  int idx = ranges::max_element(all(dp[N])) - dp[N].begin();
  vi ret;
  while(idx != -1){
    ret.emplace_back(A[idx]);
    idx = prev[idx];
  }
  reverse(all(ret));
  return ret;
}


//dp[i][len] i列目まで見たときlenの長さを作れる最小のインデックス
//と考えるとin-place化してdp[len]とできる
//o(NlogN)
vi get_LIS2(vi& A){
  int N = A.size();
  vi dp(N + 1, inf);

  rep(i, N){
    int idx = lower_bound(all(dp), A[i]) - dp.begin();
    dp[idx] = A[i];
  }

  vi ret;
  int idx = 0;
  while(dp[idx] != inf)ret.emplace_back(dp[idx]), idx++;

  return ret;
}


struct dat{ int id, val; };
dat op(dat a, dat b){
  if(a.id == -1)return b;
  if(b.id == -1)return a;
  if(a.val > b.val)return a;
  else if(a.val < b.val) return b;
  else if(a.id < b.id) return a;
  else return b;
}
dat e(){ return {-1,0}; }

//dp[i][a] i列目まで見たとき最後の要素がaとなる最長の長さ
//と考えるとin-place化してdp[a]とできる。
vi get_LIS3(vi& A){
  int N = A.size();

  CC cc;
  rep(i, N)cc.add(A[i]);
  vector<dat> datA(cc.size());
  repr(i, cc.size())datA[i] = {-1,0};
  segtree<dat, op, e> seg(datA);

  vi preb(N, -1);
  rep(i, N){
    int x = cc(A[i]);
    dat d = seg.prod(0, x);
    seg.set(x, {i ,d.val + 1});
    preb[i] = d.id;
  }

  vi ret;
  int idx = seg.all_prod().id;
  while(idx != -1)ret.emplace_back(A[idx]), idx = preb[idx];
  reverse(all(ret));
  return ret;
}

int main(){
  int N; cin >> N;
  vi A(N), B(N);
  rep(i, N)cin >> A[i] >> B[i];

  vi idx(N);
  rep(i, N)idx[i] = i;

  sort(all(idx), [&](int a, int b){
    if(A[a] != A[b]) return A[a] < A[b];
    else return B[a] > B[b];
    });

  vi sortB(N);
  rep(i, N)sortB[i] = B[idx[i]];

  vi LIS = get_LIS3(sortB);
  cout << LIS.size() << el;
  // print_vec(LIS);

  return 0;
}
