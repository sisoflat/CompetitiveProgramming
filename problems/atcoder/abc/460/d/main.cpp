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
  int H, W; cin >> H >> W;
  vector<vector<bool>> Grid(H, vector<bool>(W, false));
  queue<pii> que;
  vvi dist(H, vi(W, -1));
  int cnt = 0;
  rep(i, H){
    string s; cin >> s;
    rep(j, W){
      if(s[j] == '#'){
        Grid[i][j] = s[j] == '#';
        cnt++;
      }
    }
  }

  if(cnt == W * H || cnt == 0){
    rep(i, H){
      rep(j, W){
        cout << '.';
      }
      cout << el;
    }
    return 0;
  }

  vpii move = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
  auto out = [&](int row, int col){
    return (row < 0 || H <= row || col < 0 || W <= col);
    };

  rep(i, H){
    rep(j, W){
      if(!Grid[i][j])continue;
      for(auto [drow, dcol] : move){
        int nrow = i + drow, ncol = j + dcol;
        if(out(nrow, ncol))continue;
        if(dist[nrow][ncol] != -1)continue;
        if(!Grid[nrow][ncol]){
          dist[nrow][ncol] = 1;
          que.push({nrow,ncol});
        }
      }
    }
  }

  while(!que.empty()){
    auto [row, col] = que.front(); que.pop();
    for(auto [drow, dcol] : move){
      int nrow = row + drow, ncol = col + dcol;
      if(out(nrow, ncol))continue;
      if(dist[nrow][ncol] != -1)continue;
      dist[nrow][ncol] = dist[row][col] + 1;
      que.push({nrow,ncol});
    }
  }

  rep(i, H){
    rep(j, W){
      if(dist[i][j] % 2 == 0)cout << '#';
      else cout << '.';
    }
    cout << el;
  }

  return 0;
}
