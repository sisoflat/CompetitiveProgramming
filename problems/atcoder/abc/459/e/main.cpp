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

#include <atcoder/all>
using namespace atcoder;

using mint = modint998244353;

//////////////////////////////////////////////////

vector<mint> inv_fact;
void prepare(int n){
  mint fact = 1;
  reps(i, 1, n + 1)
    fact *= i;

  inv_fact.resize(n + 1);
  inv_fact[n] = fact.inv();

  repr(i, n)
    inv_fact[i] = inv_fact[i + 1] * (i + 1);
}

mint nCk(ll n, int k){
  mint ans = 1;
  for(ll i = n; i >= n - k + 1; i--)
    ans *= i;
  return ans * inv_fact[k];
}

int main(){
  int N; cin >> N;
  vvi G(N);
  reps(i, 1, N){
    int p; cin >> p; --p;
    G[p].emplace_back(i);
    G[i].emplace_back(p);
  }
  vi C(N), D(N);
  rep(i, N) cin >> C[i];
  rep(i, N) cin >> D[i];

  prepare(1e6);

  vector<mint> val(N);
  bool ok = true;

  auto dfs = [&](auto dfs, int v, int p) -> ll{
    ll rem = C[v];
    for(int nv : G[v]){
      if(nv == p)continue;
      rem += dfs(dfs, nv, v);
    }
    if(D[v] > rem){
      ok = false;
      return 0;
    }
    else{
      val[v] = nCk(rem, D[v]);
      return rem - D[v];
    }
    };

  dfs(dfs, 0, -1);
  if(!ok){
    cout << 0;
    return 0;
  }
  else{
    mint ans = 1;
    rep(i, N){
      ans *= val[i];
    }

    cout << ans.val();
  }

  return 0;
}
