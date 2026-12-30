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

// #include <atcoder/modint>
// using namespace atcoder;
// using mint = modint1000000007;
const int MOD = 1e9 + 7;
//////////////////////////////////////////////////

//これはただKを受け取って[0,K]にある数の個数（K+1）を返すだけの桁dp
void solve1(){
  string K; cin >> K;

  int digit = K.size();
  vvi dp(digit + 1, vi(2));
  dp[0][0] = 1;

  rep(i, digit){
    //lessがfalseであるときは上位の桁が一致しているときなので
    //今見ている桁は指定された値以下でなければならないし、
    //指定された値を選んだ場合は次の桁のlessもfalse,未満であればtrueとなる。
    int less = 0;
    int limit = K[i] - '0';
    rep(j, limit)dp[i + 1][1] += dp[i][0];
    dp[i + 1][0] += dp[i][0];

    //lessがtrueであるときは上位の桁が一致しておらず、それより小さいことが保証されている
    //のでいま見ている桁は0から9まで好きな値を取ることができ、
    //次の桁のlessはそのままtrueとなる
    less = 1;
    rep(j, 10)dp[i + 1][1] += dp[i][1];

  }
  cout << dp[digit][0] + dp[digit][1];
  return;
}

//solve1を賢く書き直したもの
void solve2(){
  string K; cin >> K;
  int D; cin >> D;

  int digit = K.size();
  vvi dp(digit + 1, vi(2));
  dp[0][0] = 1;

  rep(i, digit){
    rep(less, 2){
      int limit = less ? 9 : K[i] - '0';
      rep(j, limit + 1){
        //lessがtrueだったなら次もtrueだし、lessがfalseならその値未満のときはtrueになる
        //というのがless || j < K[i]-'0'
        dp[i + 1][less || j < K[i] - '0'] += dp[i][less];
      }
    }
  }
  cout << dp[digit][0] + dp[digit][1];
}

//これは間違えて作った「1以上K以下のDの倍数の個数」を求める桁DP
void solve3(){
  string K; cin >> K;
  int D; cin >> D;

  int digit = K.size();
  using vvvi = vector<vvi>;
  vvvi dp(digit + 1, vvi(2, vi(D)));
  dp[0][0][0] = 1;

  rep(i, digit){
    rep(less, 2){
      int limit = less ? 9 : K[i] - '0';
      rep(j, limit + 1){
        rep(k, D){
          dp[i + 1][less || j < K[i] - '0'][(k * 10 + j) % D]
            = (dp[i + 1][less || j < K[i] - '0'][(k * 10 + j) % D]
              + dp[i][less][k]) % MOD;
        }
      }
    }
  }
  cout << (dp[digit][0][0] + dp[digit][1][0] - 1) % MOD;
  return;
}

//やっとこさ本命「1以上K以下で桁の倍数がDの倍数である数の個数」を求める桁DP
void solve4(){
  string K; cin >> K;
  int D; cin >> D;

  int digit = K.size();
  using vvvi = vector<vvi>;
  vvvi dp(digit + 1, vvi(2, vi(D)));
  dp[0][0][0] = 1;

  rep(i, digit){
    rep(less, 2){
      int limit = less ? 9 : K[i] - '0';
      rep(j, limit + 1){
        rep(k, D){
          dp[i + 1][less || j < K[i] - '0'][(k + j) % D]
            = (dp[i + 1][less || j < K[i] - '0'][(k + j) % D]
              + dp[i][less][k]) % MOD;
        }
      }
    }
  }

  //MODで余りを出すときに引き算するときは注意
  //余りが0になってそのうえで引き算されて負の数になってしまう場合がある（一敗）
  int ans = (dp[digit][0][0] + dp[digit][1][0]) % MOD - 1;
  if(ans >= 0)cout << ans;
  else cout << MOD + ans;
  return;
}
int main(){
  solve4();
  return 0;
}
