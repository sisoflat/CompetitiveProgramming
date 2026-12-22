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
  ll h, w, k; cin >> h >> w >> k;
  vector<vector<bool>> Grid(h, vector<bool>(w));
  vpii Pos;
  rep(i, h){
    string s; cin >> s;
    rep(j, w){
      if(s[j] == '#'){
        Grid[i][j] = true;
        Pos.push_back({i,j});
      }
    }
  }

  //未探索領域は-1、初期値として安全なマスに0をいれる
  //最終的には何マス使って移動したかを記録する
  vvi Dist(h, vi(w));
  vector<bool> bomb_h(h, false);
  vector<bool> bomb_w(w, false);
  for(auto [hi, wi] : Pos){
    bomb_h[hi] = true;
    bomb_w[wi] = true;
  }
  rep(i, h)rep(j, w){
    Dist[i][j] = (!bomb_h[i] && !bomb_w[j]) ? 0 : -1;
  }

  queue<pii> Pos_q;
  rep(i, h)rep(j, w)if(Dist[i][j] == 0)Pos_q.push({i,j});

  vpii move = {{1,0},{0,1},{-1,0},{0,-1}};

  while(!Pos_q.empty()){
    auto [ch, cw] = Pos_q.front();
    Pos_q.pop();

    if(Dist[ch][cw] >= k)continue;

    for(auto [dh, dw] : move){
      auto [nh, nw] = make_pair(ch + dh, cw + dw);
      if(nw > w - 1 || nw < 0 || nh > h - 1 || nh < 0 || Grid[nh][nw])continue;
      if(Dist[nh][nw] != -1)continue;

      Dist[nh][nw] = Dist[ch][cw] + 1;
      Pos_q.push({nh,nw});

    }
  }

  int cnt = 0;
  rep(i, h)rep(j, w)if(Dist[i][j] != -1 && !Grid[i][j])cnt++;
  cout << cnt;

  return 0;
}
