#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
  int N,Q;
  cin >> N >> Q;
  vector<int> A(N);
  vector<long long> tri(N);
  vector<long long> AS(N),ASS(N);
  rep(i,N)cin >> A[i];
  AS[0]=A[0];
  ASS[0]=AS[0];
  for(int i=1;i<N;i++){
    AS[i]=AS[i-1]+A[i];
    ASS[i]=ASS[i-1]+AS[i];
  }
  // rep(i,N) rep(j,i+1) AS[i]+=A[j];
  // rep(i,N) rep(j,i+1) ASS[i]+=AS[j];
  for(int i=0;i<N;i++) tri[i]=(i==0)?1:(tri[i-1]+i+1);

  // rep(i,N)cout<<A[i]<<", ";
  // cout<<endl;
  // rep(i,N)cout<<AS[i]<<", ";
  // cout<<endl;
  // rep(i,N)cout<<ASS[i]<<", ";
  // cout<<endl;
  // rep(i,N)cout<<tri[i]<<", ";
  // cout<<endl;

  auto getSum = [&](long long x)->long long{
    if(x == 0)return 0;
    if(x == 1)return A[0];

    int ASS_id =lower_bound(tri.begin(),tri.end(),x) - tri.begin()-1;
    //cout<<ASS_id<<", "<<ASS[ASS_id]<<", "<<AS[x-tri[ASS_id]-1]<<", "<<ASS[ASS_id] + AS[x-tri[ASS_id]] ;
    return ASS[ASS_id] + AS[x-tri[ASS_id]-1];
  };
  getSum(2);

  rep(qi,Q){
    long long L,R;
    cin >> L >> R;
    cout<<getSum(R)-getSum(L-1)<<endl;
  }

  return 0;
}

//回答例と同じロジックで動いているはずなのだが実行時間が足りない
//なんで？？