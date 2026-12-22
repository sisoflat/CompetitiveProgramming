#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n;
  cin >> n;
  vector<int> a(n);
  int ans=0;
  rep(i,n){
    int temp;
    cin >> temp;
    if((i+1)%2==1) ans+=temp;
  }
  cout<<ans;
  return 0;
}