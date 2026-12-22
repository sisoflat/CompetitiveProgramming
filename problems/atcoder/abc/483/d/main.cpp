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
  int N; cin >> N;
  vll A(N);
  rep(i, N) cin >> A[i];
  vll SA(N + 1); SA[0] = 0;
  rep(i, N)SA[i + 1] = SA[i] + A[i];

  vll SALm(N + 1), SALM(N + 1);
  SALm[0] = 0; SALM[0] = 0;
  rep(i, N){
    SALm[i + 1] = (SA[i + 1] < SALm[i]) ? SA[i + 1] : SALm[i];
    SALM[i + 1] = (SA[i + 1] > SALM[i]) ? SA[i + 1] : SALM[i];
  }

  vll SARm(N + 1), SARM(N + 1);
  SARm[N] = SA[N]; SARM[N] = SA[N];
  repr(i, N){
    SARm[i] = (SA[i] < SARm[i + 1]) ? SA[i] : SARm[i + 1];
    SARM[i] = (SA[i] > SARM[i + 1]) ? SA[i] : SARM[i + 1];
  }

  ll ans = SALM[N] - SALm[N] + 1;
  rep(i, N){
    chmax(ans,
      max(SALM[i], SARM[i + 1] - 2 * A[i]) - min(SALm[i], SARm[i + 1] - 2 * A[i]) + 1);
  }
  cout << ans;


  return 0;
}
