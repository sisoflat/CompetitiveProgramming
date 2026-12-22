#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,k;
  cin>>n>>k;
  vector<int>A(n),sortedA(n);
  rep(i,n) cin>>A[i];
  rep(i,n) sortedA[i]=A[i];
  sort(sortedA.begin(),sortedA.end());

  int l=-1,r=-1;
  rep(i,n){
    if(A[i]!=sortedA[i]){
      l=i;
      break;
    }
  }
  for(int i=n-1;i>=0;i--){
    if(A[i]!=sortedA[i]){
      r=i;
      break;
    }
  }
  if(r-l+1<=k || l==-1)cout<<"Yes";
  else cout<<"No";

  return 0;
}