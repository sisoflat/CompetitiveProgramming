#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,m;
  cin>>n>>m;
  vector<int> human(n);
  rep(i,m)human[i%n]++;
  rep(i,n)cout<<human[i]<<endl;
  return 0;
}