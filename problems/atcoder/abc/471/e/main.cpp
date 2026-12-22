#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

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

using mint = modint998244353;

int main(){
  int n, k; cin >> n >> k;
  vector<mint> A(n);
  rep(i, n){
    int a; cin >> a;
    A[i] = a;
  }

  vector<mint> factual(n); factual[0] = 1; factual[1] = 1;
  reps(i, 2, n)factual[i] = factual[i - 1] * i;

  auto nCk = [&](int N, int K)->mint{
    if(N < K){
      cout << "error";
      return 0;
    }
    else if(K < 0)return 0;
    if(K == 0) return 1;
    return factual[N] / factual[K] / factual[N - K];
    };

  mint score = 0;
  //(n-1)C(k-1) * Ai^2
  rep(i, n)score += nCk(n - 1, k - 1) * A[i].pow(2);


  //n-2 C k-2  * ((A0,A1,,,An-1)^2 - (A0^2 + A1^2,,,An-1^2))
  mint A_sum = 0;
  rep(i, n) A_sum += A[i];
  mint term = A_sum.pow(2);
  rep(i, n) term -= A[i].pow(2);
  score += nCk(n - 2, k - 2) * term;

  cout << score.val();


  return 0;
}
