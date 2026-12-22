#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

int main() {
  int n,m;
  ll k,x,y;
  cin>>n>>m>>k>>x>>y;
  vector<ll>A(n),B(m);
  rep(i,n)cin>>A[i];
  rep(i,m)cin>>B[i];
  sort(A.begin(),A.end());
  sort(B.begin(),B.end());

  //ドリンクを安い順にd個買ったときの残金
  vector<ll>x_d,y_d;
  x_d.emplace_back(x);
  y_d.emplace_back(y);

  //ドリンクから買ってみる
  //安い順にd個買ったときに1ドル・kドル紙幣がどうなるか記録
  for(int i=0; i<m;i++){
    int used_bill = (B[i]+k-1)/k;

    if(used_bill > y_d[i])break;
    x_d.emplace_back(x_d[i]+(k*used_bill)-B[i]);
    y_d.emplace_back(y_d[i]-used_bill);
  }

  // cout<<"x: ";
  // rep(i,x_d.size()){
  //   cout<<x_d[i]<<" ";
  // }

  vector<ll> AS(n+1);
  AS[0]=0;
  rep(i,n)AS[i+1]=AS[i]+A[i];

  int max_cnt=0;
  for(int d=0;d<(int)x_d.size();d++){
    ll money=x_d[d]+y_d[d]*k;
    ll cnt=d;

    //moneyをぎりぎり超えないだけデザートを買ったときの個数
    cnt += upper_bound(AS.begin(),AS.end(),money)-AS.begin()-1;
    if(max_cnt<cnt)max_cnt=cnt;
  }
  cout<<max_cnt;

  return 0;
}