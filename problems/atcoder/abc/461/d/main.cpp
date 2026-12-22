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

int main(){
  int H, W, K; cin >> H >> W >> K;
  vvi Grid(H, vi(W));

  rep(i, H){
    string s; cin >> s;
    rep(j, W)Grid[i][j] = (s[j] == '1') ? 1 : 0;
  }

  //S_col_row[i][j] i列目の[0,j)行の累積和
  vvi S_col_row(W, vi(H + 1, 0));
  rep(i, W) reps(j, 1, H + 1)
    S_col_row[i][j] = S_col_row[i][j - 1] + Grid[j - 1][i];



  auto get_pair = [&](int r1, int r2){
    vi SSrow(W + 1, 0);
    reps(i, 1, W + 1)SSrow[i] = SSrow[i - 1] + S_col_row[i - 1][r2] - S_col_row[i - 1][r1];

    auto count = [&](int k){
      if(k < 0)return 0ll;
      int r = 0;
      ll cnt = 0;
      rep(l, W){
        while(r < W && SSrow[r + 1] - SSrow[l] <= k)
          r++;
        cnt += r - l;
      }
      return cnt;
      };
    return count(K) - count(K - 1);
    };

  ll sum = 0;
  rep(i, H){
    reps(j, i, H){
      sum += get_pair(i, j + 1);
    }
  }

  cout << sum;

  return 0;
}
