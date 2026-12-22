#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n;
  cin>>n;

  int c1=0,c10=0,c100=0;
  rep(i,n){
    int a;
    cin>>a;

    int oturi=(a+1000-1)/1000 * 1000 - a;

    c1+=oturi%10;
    c10+=(oturi/10)%10;
    c100+=(oturi/100)%10;
  }
  cout<<c1<<" ";
  cout<<c10<<" ";
  cout<<c100<<" ";
  return 0;
}