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


int main(){
  int n, q; cin >> n >> q;
  vi P(n);
  vi Pp(n);
  rep(i, n)cin >> P[i];
  rep(i, n)Pp[P[i] - 1] = i + 1;

  int ch_cnt = 0;

  rep(qi, q){
    int b; cin >> b;
    if(b == 1){
      int x, y; cin >> x >> y; x--; y--;
      if(ch_cnt % 2 == 0){
        int px = P[x], py = P[y];
        P[x] = py; P[y] = px;

        int tmp = Pp[px - 1];
        Pp[px - 1] = Pp[py - 1]; Pp[py - 1] = tmp;
      }
      else{
        int px = Pp[x], py = Pp[y];
        Pp[x] = py; Pp[y] = px;

        int tmp = P[px - 1];
        P[px - 1] = P[py - 1]; P[py - 1] = tmp;
      }

    }
    else{
      ch_cnt++;
    }
  }

  if(ch_cnt % 2 == 0)print_vec(P);
  else print_vec(Pp);

  return 0;
}
