#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,q;
  cin>>n>>q;
  vector<int>l(n),r(n);
  l[0]=-1;
  rep(i,n-1)cin>>l[i+1];
  r[n-1]=-1;
  rep(i,n-1)cin>>r[i];

  vector<int>minL(n),minR(n);
  {
    int min=r[0];
    for(int i=0;i<n-1;i++){
      if(r[i]<min) min=r[i];
      minR[i]=min;
    }
    min=l[n-1];
    for(int i=n-1;i>0;i--){
      if(l[i]<min) min=l[i];
      minL[i]=min;
    }
  }

  // rep(i,n-1)cout<<minL[i+1]<<", ";
  // cout<<endl;
  // rep(i,n-1)cout<<minR[i]<<", ";
  // cout<<endl;


  rep(qi,q){
    int s,t;
    cin>>s>>t;

    int min=0;
    if(s<t) min=(r[s-1] < l[s-1] + minR[s-2] || s==1) ? r[s-1] : l[s-1] + minR[s-2];
    else min=(l[s-1] < r[s-1] + minL[s] || s==n) ? l[s-1] : r[s-1] + minL[s];

    cout<<min<<endl;
  }

  return 0;
}