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
#define allr(obj) obj.rbegin(), obj,rend()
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

//頂点v以下の部分木の頂点数 ついでに帰れないように枝も切る
int dfs(vvi& G, int v, vi& Cnt_g){
  if(G[v].empty()){
    Cnt_g[v] = 1;
    return 1;
  }

  int sum = 0;
  for(int nv : G[v]){
    G[nv].erase(find(all(G[nv]), v));
    sum += dfs(G, nv, Cnt_g);
  }
  Cnt_g[v] = sum + 1;
  return Cnt_g[v];
}

int main(){
  int n; cin >> n;
  vvi G(n);
  vector<pii> Edges;
  rep(i, n - 1){
    int a, b; cin >> a >> b; a--; b--;
    G[a].push_back(b);
    G[b].push_back(a);
    Edges.push_back({a,b});
  }


  //Cnt_g[i]にその頂点以下の頂点数を記録
  vi Cnt_g(n);
  dfs(G, Edges[0].first, Cnt_g);


  //SScore[i]に頂点i以下に足すべき点数を入れていく
  vll SScore(n);
  reps(i, 1, n){
    auto [v1, v2] = Edges[i - 1];

    int child_v = (Cnt_g[v1] < Cnt_g[v2]) ? v1 : v2;
    if(Cnt_g[child_v] > n / 2)SScore[child_v] += i;
    else{
      SScore[child_v] += -i;
      SScore[Edges[0].first] += i;
    }
  }

  // for(int s : SScore)cout << s << spa;
  // return 0;

  //親から子へScoreを累積していく
  int v = Edges[0].first;
  stack<int> st({v});
  while(!st.empty()){
    v = st.top();
    st.pop();
    for(int nv : G[v]){
      SScore[nv] += SScore[v];
      st.push(nv);
    }
  }

  print_vec(SScore);
  return 0;
}
