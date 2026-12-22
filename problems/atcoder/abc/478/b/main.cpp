#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,v;
  cin>>n>>v;
  vector<int> w(n);
  rep(i,n) cin>>w[i];

  int max=0;
  rep(i,n){
    rep(j,n){
      rep(k,n){
        if(i!=j && j!=k && k!=i && i+j+k+3<=v){
          int w_sum=w[i]+w[j]+w[k];
          max=(max>w_sum)?max:w_sum;
        }
      }
    }
  }
  cout<<max;
  return 0;
}