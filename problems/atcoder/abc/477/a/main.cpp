#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  char c;
  cin>>c;
  vector<char> singouki = {'B','Y','R'};
  rep(i,3){
    if(singouki[i]==c)cout<<singouki[(i+1)%3];
  }
  return 0;
}