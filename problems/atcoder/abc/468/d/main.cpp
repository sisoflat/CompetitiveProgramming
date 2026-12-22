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
  string s; cin >> s;
  int n = s.size();

  //中心cから左右に長さlenだけ動いた時の回文(1文字違い許容)の個数 ただし中心1つは足してない
  auto kaibun = [&](int c, int len, bool is_even){
    int cnt = 0;
    vector<bool> is_match(n);
    int l = c - 1, r = (is_even) ? c : c + 1;
    rep(i, len){
      if(s[l - i] == s[r + i])is_match[r + i] = true;
    }
    int cnt_unmatch = 0;
    rep(i, len){
      if(!is_match[r + i])cnt_unmatch++;
      if(cnt_unmatch >= 2)break;
      cnt++;
    }
    return cnt;
    };

  int cnt = 0;
  rep(c, n){
    int len_even = min(c, n - c);
    int len_odd = min(c, n - 1 - c);

    cnt++;
    cnt += kaibun(c, len_even, true);
    cnt += kaibun(c, len_odd, false);
  }
  cout << cnt;
  return 0;
}
