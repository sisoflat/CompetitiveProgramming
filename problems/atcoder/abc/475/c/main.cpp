#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,s;
  ll cost;
  cin>>n>>s>>cost;
  s--;
  
  vector<int>A(n-1);
  rep(i,n-1)cin>>A[i];

  //累積和を取っておく
  vector<ll>AS(n);
  AS[0]=0;
  rep(i,n-1) AS[i+1]=AS[i]+A[i];

  int max_cnt=0;
  for(int l=0;l<=s;l++){
    for(int r=n-1;r>=s;r--){
      if(max_cnt<r-l+1){
        ll l_first = (AS[s]-AS[l])*2 + AS[r]-AS[s];
        if(l_first<=cost) max_cnt=r-l+1;

        ll r_first = (AS[r]-AS[s])*2 + AS[s]-AS[l];
        if(r_first<=cost) max_cnt=r-l+1;
      }
    }
  }
  cout<<max_cnt;

  return 0;
}