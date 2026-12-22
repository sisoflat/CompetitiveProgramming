#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  ll N;
  cin >> N;

  ll ans = 0;
  for(int l=3;l<=19;l++){
    for(ll a=1;;a++){
      //初項a長さ1交差1の総積で超えてしまうようなら諦める
      {
        ll n=N;
        rep(i,l) n /= a+i;
        if (n==0)break;
      }
      //総積がNをギリギリ超えない交差diを探す。1~diに関してはNを超えないためdiをカウントに足して良い
      //dは単調増加なので2分探索で探す

      auto judge = [&](ll d)->bool{
        ll n=N;
        rep(i,l) n /= (a+d*i);
        return n>=1;
      };

      ll l=1, r=1e9;
      while(l+1<r){
        ll p = (l+r)/2;
        if(judge(p))l=p; else r=p;
      }
      ans += l;
    }
  }
  cout << ans << endl;
  return 0;
}