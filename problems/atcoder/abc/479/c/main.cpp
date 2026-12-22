#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,w;
  cin>>n>>w;
  vector<int> a(n),b(n);
  rep(i,n) cin >>a[i]>>b[i];
  
  ll max=0;
  for(int i=0;i < 1<<n;i++){
    ll sumA=0,sumB=0;
    rep(j,n){
      if(i>>j & 1){
        sumA+=a[j];
        sumB+=b[j];
      }
    }
    if(max<sumA)if(sumB<=w)max=sumA;
  }

  cout<<max;

  return 0;
}