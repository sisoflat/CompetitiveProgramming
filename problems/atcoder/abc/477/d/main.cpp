#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,q;
  cin>>n>>q;
  vector<char>color(n,'a');
  int last=0;
  char c='a';
  vector<int>remove_mask_t(n,0);
  vector<bool>mask(n);

  rep(qi,q){
    int type;
    cin>>type;

    if(type==1){
      int x;
      cin>>x;
      x--;
      if(mask[x]){
        remove_mask_t[x]=qi+1;
      }else{
        if(last > remove_mask_t[x])color[x]=c;
      }
      mask[x] = !mask[x];
    }else if(type==2){
      last=qi+1;
      cin>>c;
    }
  }
  rep(i,n){
    if(!mask[i])if(last > remove_mask_t[i])color[i]=c;
    cout<<color[i];
  }
  return 0;
}