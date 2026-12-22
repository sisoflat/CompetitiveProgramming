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

inline void print_ld(ld x, int precision = 10){ printf("%.*Lf\n", precision, x); return; }
//////////////////////////////////////////////////


int main(){
  int N, K; cin >> N >> K;
  string S; cin >> S;

  auto judge = [&](ld p)->bool{
    vector<ld> A(N);
    rep(i, N)A[i] = (S[i] == 'o') ? (ld)1 - p : -p;
    vector<ld> SA(N + 1);
    rep(i, N)SA[i + 1] = SA[i] + A[i];
    vector<ld> mSA(N + 1);
    rep(i, N)mSA[i + 1] = min(SA[i + 1], mSA[i]);

    int r = 0, sum = 0;
    rep(l, N){
      while(S[l] != 'o')l++;
      while(r < N && sum != K){
        if(S[r] == 'o')sum++;
        r++;
      }
      if(r == N && sum != K)return false;
      if(SA[r] - mSA[l] >= 0)return true;
      if(r == N)return false;
      sum--;
    }
    return false;
    };

  ld lp = 0, rp = 1, midp;
  rep(i, 20){
    midp = (lp + rp) / 2;
    if(judge(midp))lp = midp;
    else rp = midp;
  }
  print_ld(lp, 20);

  return 0;
}
