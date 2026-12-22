#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,d;
  cin>>n>>d;
  vector<int> people(n);
  rep(i,n)cin>>people[i];

  vector<int> special;
  rep(i,n){
    int min=abs(people[i] - people[(i+1)%n]);
    rep(j,n){
      if(i!=j){
        int dist=abs(people[i]-people[j]);
        if(dist<min) min=dist;
      }
    }
    if(min>=d)special.emplace_back(i+1);
  }
  cout<<special.size()<<endl;
  rep(i,special.size())cout<<special[i]<<" ";
  return 0;
}