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
inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };

#pragma endregion Template

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////

void solve(){
  int A, B, X, Y; cin >> A >> B >> X >> Y;
  X = abs(X); Y = abs(Y);

  ll sum = 0;
  int mAB, MAB;
  if(A < B){
    mAB = A; MAB = B;
  }
  else{
    mAB = B; MAB = A;
  }

  sum += (ll)min(X, Y) * 2 * mAB;
  if(X == Y){
    cout << sum << el;
    return;
  }

  ll Y_X = abs(Y - X);
  if((Y > X && A < B) || (X > Y && B < A)){
    if(Y_X % 2 == 0)sum += min(Y_X * 2 * mAB, Y_X / 2 * (A + B));
    else sum += min(Y_X / 2 * 4 * mAB + 3 * mAB, Y_X / 2 * (A + B) + MAB);
  }
  else{
    if(Y_X % 2 == 0)sum += min(Y_X * 2 * mAB, Y_X / 2 * (A + B));
    else sum += min(Y_X / 2 * 4 * mAB + mAB, Y_X / 2 * (A + B) + mAB);
  }
  cout << sum << el;
}

int main(){
  int T; cin >> T;
  rep(ti, T)solve();

  return 0;
}
