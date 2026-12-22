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
using vb = vector<bool>;
using vvb = vector<vb>;
using pii = pair<int, int>;
using vpii = vector<pii>;
using pll = pair<ll, ll>;
using vpll = vector<pll>;

#define reps(i, a, n) for(int i = a; i < (int)(n); i++)
#define rep(i, n) reps(i, 0, n)
#define repr(i, n) for(int i = n - 1; i >= 0; i--)
#define REP(i, n) reps(i, 1, n+1)
#define REPR(i, n) for(int i = n; i >= 1; i--)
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
const vpii move8 = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
const vpii move4 = {{1,0},{0,1},{-1,0},{0,-1}};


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
inline void print_ld(ld x, int precision = 10){ printf("%.*Lf\n", precision, x); return; }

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
template<typename T>inline bool isout(const vector<vector<T>>& A, int i, int j){
  return (i < 0 || (int)A.size() <= i || j < 0 || (int)A[i].size() <= j);
};

inline vi mkidx(int n){ vi idx(n); iota(all(idx), 0); return idx; };

#pragma endregion Template

//#include <atcoder/all>
//using namespace atcoder;

//////////////////////////////////////////////////

//文字列sの中で部分列tを含む最小の範囲をペアとして取得する
vpii get_pairs(string s, string t){
  int ti = 0, l, r;
  vpii ret;
  rep(i, s.size()){
    if(s[i] == t[ti]){
      ti++;
      if(ti == (int)t.size()){
        ti--;
        r = i;
        for(int j = r; j >= 0; j--){
          if(s[j] == (int)t[ti]){
            ti--;
            if(ti == -1){
              ti++;
              l = j;
              ret.emplace_back(l, r + 1);
              i = l;
              break;
            }
          }
        }
      }
    }
  }
  return ret;
}

int main(){
  string S, T; cin >> S >> T;

  vpii lr_pair = get_pairs(S, T);

  ll sum = 0;
  int l, r;

  //部分列をギリギリ含まない最大の部分文字列の範囲を求めて、それの中で作れる部分文字列の数を足してく
  if(lr_pair.size() > 0){
    rep(i, lr_pair.size()){
      l = (i == 0) ? 0 : lr_pair[i - 1].first + 1;
      r = lr_pair[i].second - 1;
      int range = r - l;
      sum += (ll)(range + 1) * range / 2;
      range = r - (lr_pair[i].first + 1);
      sum -= (ll)(range + 1) * range / 2;
    }
    l = lr_pair[lr_pair.size() - 1].first + 1;
    r = S.size();
    sum += (ll)(r - l + 1) * (r - l) / 2;
  }
  else{
    sum = (ll)S.size() * (S.size() + 1) / 2;
  }

  cout << sum;

  return 0;
}
