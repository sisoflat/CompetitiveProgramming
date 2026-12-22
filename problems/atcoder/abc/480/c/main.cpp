#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
  int N,K,T;
  cin >> N >> K >> T;
  vector<int> A(N);
  rep(i,N)cin>>A[i];
  sort(A.begin(),A.end());

  int time=0, count=0;
  for(int a:A){
    int next_time = (a<T)?a:T;
    if(next_time>time){
      int temp_count = (next_time-1-time)/K+1;
      time+=temp_count*K;
      count+=temp_count;
    }
    if(T<=time)break;

    time=a+K;
  }
    

  if(T<=time) cout<<count;
  else{
    int temp_count = (T-1-time)/K+1;
    time+=temp_count*K;
    count+=temp_count;

    cout<<count;
  }
  return 0;
}