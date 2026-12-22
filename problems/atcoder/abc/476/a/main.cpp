#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  string s;
  cin>>s;
  cout<<s;
  if(s[(int)s.length()-1]=='e')cout<<"r";
  else cout<<"er";
  return 0;
}