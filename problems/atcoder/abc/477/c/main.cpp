#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int q;
  string s,t;
  cin>>q>>s>>t;

  vector<int> t_locate ((int)s.length(),0);
  int ok=false;
  rep(i,(int)s.length()){
    if(t[0]!=s[i]){
      if(i!=0)t_locate[i]=t_locate[i-1];
      continue;
    }
    ok=true;
    rep(j,(int)t.length()){
      if(t[j]!=s[i+j]){
        ok=false;
        break;
      }
    }
    if(ok){
      if(i==0)t_locate[i]=1;
      else t_locate[i]=t_locate[i-1]+1;
    }else{
      if(i!=0)t_locate[i]=t_locate[i-1];
    }
  }
  
  rep(qi,q){
    int l,r;
    cin>>l>>r;
    l--;

    if(r-l<(int)t.length()){
      cout<<"No"<<endl;
      continue;
    }
    int s = (l==0)?0:t_locate[l-1];
    if(t_locate[r-(int)t.length()] - s >= 1){
      cout<<"Yes"<<endl;
    }
    else cout<<"No"<<endl;
  }
  return 0;
}