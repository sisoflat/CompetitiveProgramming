#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,q;
  cin>>n>>q;
  vector<vector<pair<int,int>>>event(n+1);

  //[l-1, r)の間にxというイベントが起きると考える
  //l-1で+1, rで-1するようにしてそのイベントが起きていることがわかるように
  rep(qi,q){
    int l,r,x;
    cin>>l>>r>>x;
    l--;
    event[l].emplace_back(x,1);
    event[r].emplace_back(x,-1);
  }

  //同じ種類のイベントは複数起きてもカウントは1回にする必要がある
  vector<int> cnt(q+1,0);
  int num=0;
  rep(i,n){
    for(auto [x,a]:event[i]){
      if(cnt[x])num--;
      cnt[x]+=a;
      if(cnt[x])num++;
    }
    cout<<num<<" ";
  }
  return 0;
}