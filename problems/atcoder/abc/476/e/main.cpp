#include <bits/stdc++.h>
#include <atcoder/segtree.hpp>
using namespace std;
using namespace atcoder;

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


pii op_min(pii a, pii b){ return (a.first < b.first) ? a : b; };
pii op_max(pii a, pii b){ return (a.first > b.first) ? a : b; };
pii e_min(){ return{inf,-1}; };
pii e_max(){ return{-1,-1}; };


int main(){
  int n, m; cin >> n >> m;
  vpii P(n);
  rep(i, n){
    int p; cin >> p; P[i] = {p,i};
  }
  segtree < pii, op_min, e_min> seg_min(P);
  segtree < pii, op_max, e_max > seg_max(P);


  rep(i, m){
    int l, r; cin >> l >> r; l--;
    pii min = seg_min.prod(l, r);
    pii max = seg_max.prod(l, r);
    seg_min.set(max.second, {min.first, max.second});
    seg_min.set(min.second, {max.first, min.second});
    seg_max.set(max.second, {min.first, max.second});
    seg_max.set(min.second, {max.first, min.second});
  }

  rep(i, n){
    cout << seg_min.get(i).first << spa;
  }

  return 0;
}
