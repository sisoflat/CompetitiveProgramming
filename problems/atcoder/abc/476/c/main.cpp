#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n;
  cin>>n;
  priority_queue<int,vector<int>,greater<int>>vest3;
  rep(i,3){
    int x;
    cin>>x;
    vest3.push(x);
  }

  cout<<vest3.top()<<endl;

  for(int i=3;i<n;i++){
    int x;
    cin>>x;

    if(vest3.top()<x){
      vest3.push(x);
      vest3.pop();
    }
    cout<<vest3.top()<<endl;
  }
  return 0;
}