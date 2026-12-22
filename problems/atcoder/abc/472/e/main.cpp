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

#include <atcoder/dsu>
using namespace atcoder;

//////////////////////////////////////////////////

void solve(){
  int N, M; cin >> N >> M;
  vvi G(N);
  rep(i, M){
    int a, b; cin >> a >> b; a--; b--;
    G[a].emplace_back(b);
    G[b].emplace_back(a);
  }

  vi visited(N, -1); visited[0] = 0;
  vi parent(N); parent[0] = -1;
  int goal_v = -1;

  auto dfs = [&](auto dfs, int v, int p, int c) -> bool{
    for(int nv : G[v]){
      int nc = (c + 1) % 2;
      if(nv == p)continue;
      if(visited[nv] != -1){
        if(visited[nv] == c){
          goal_v = nv;
          parent[nv] = v;
          return true;
        }
        continue;
      }
      visited[nv] = nc;
      parent[nv] = v;
      if(dfs(dfs, nv, v, nc))return true;
    }
    return false;
    };

  dfs(dfs, 0, -1, 0);

  if(goal_v == -1){
    cout << -1 << el;
    return;
  }

  vi ans;
  int cv = goal_v;
  do{
    ans.emplace_back(cv + 1);
    cv = parent[cv];
  } while(cv != goal_v);

  cout << ans.size() << el;
  rep(i, ans.size())cout << ans[i] << spa;
  cout << el;

  return;
}

int main(){
  int T; cin >> T;
  rep(i, T)solve();
  return 0;
}
