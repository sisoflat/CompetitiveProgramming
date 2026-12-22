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

void solve(){
  string S; cin >> S;
  vi alp_cnt((int)abc.size());
  rep(i, S.size()){
    alp_cnt[S[i] - 'a']++;
  }

  int max_i = ranges::max_element(all(alp_cnt)) - alp_cnt.begin();

  if(((int)S.size() + 1) / 2 < alp_cnt[max_i])No;
  else{
    Yes;

    //出現数の多い文字順に処理する
    vi idx = mkidx(abc.size());
    sort(all(idx), [&](int a, int b){return alp_cnt[a] > alp_cnt[b]; });

    string ans(S.size(), ' ');
    int pos = 0;
    for(int idx_c : idx){
      rep(i, alp_cnt[idx_c]){
        ans[pos] = abc[idx_c];
        pos += 2;
        if(pos >= (int)S.size())pos = 1;
      }
    }
    cout << ans << el;
  }
}

int main(){
  int T; cin >> T;
  rep(ti, T)solve();

  return 0;
}
