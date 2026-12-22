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
  int H, W; cin >> H >> W;
  vector<string> Grid(H);
  rep(i, H)cin >> Grid[i];

  auto erasable_row = [&](int row){
    rep(i, W)if(Grid[row][i] == '#')return false;
    return true;
    };
  auto erasable_col = [&](int col){
    rep(i, H)if(Grid[i][col] == '#')return false;
    return true;
    };

  pii row_edge, col_edge;

  {
    int i = 0;
    while(i < H){
      if(erasable_row(i))i++;
      else break;
    }
    row_edge.first = i;

    i = H - 1;
    while(row_edge.first < i){
      if(erasable_row(i))i--;
      else break;
    }
    row_edge.second = i;

    i = 0;
    while(i < W){
      if(erasable_col(i))i++;
      else break;
    }
    col_edge.first = i;

    i = W - 1;
    while(col_edge.first < i){
      if(erasable_col(i))i--;
      else break;
    }
    col_edge.second = i;
  }

  for(int i = row_edge.first; i <= row_edge.second; i++){
    for(int j = col_edge.first; j <= col_edge.second; j++){
      cout << Grid[i][j];
    }
    cout << el;
  }

  return 0;
}
