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
  int n; cin >> n;
  string s; cin >> s;
  int n_o = 0, n_x = 0;
  rep(i, n){
    if(s[i] == 'o')n_o++;
    else n_x++;
  }
  vi So(n + 1); So[0] = 0;
  rep(i, n) So[i + 1] = So[i] + ((s[i] == 'o') ? 1 : 0);
  vi Sx(n + 1); Sx[0] = 0;
  rep(i, n) Sx[i + 1] = Sx[i] + ((s[i] == 'x') ? 1 : 0);

  vi Idx_x(n_x + 1);
  int cnt_x = 0;
  rep(i, n){
    if(s[i] == 'x'){
      cnt_x++;
      Idx_x[cnt_x] = i;
    }
  }

  rep(i, n){
    int cnt_o = So[i + 1];
    if(cnt_o == 0){
      cout << i + 1 << el;
      continue;
    }
    cnt_x = Sx[i + 1];
    if(cnt_o > n_x - cnt_x){
      cout << n << el;
      continue;
    }
    cout << Idx_x[cnt_o + cnt_x] + 1 << el;
  }

  return 0;
}
