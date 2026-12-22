#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
  int N,M;
  cin >> N >> M;
  vector<string> S(N);
  rep(i,N)cin >> S[i];

  vector<int> score(N);
  rep(j,M){
    string strT;
    cin >> strT;
    
    int x=-1;
    rep(i,N) if(strT == S[i]) x = i;
    if(x != -1){
      score[x]++;
      continue;
    }

    int count_diff=0;
    rep(i,N){
      if(strT.size() != S[i].size()) continue;

      int dist=0;
      rep(k,strT.size()) if(strT[k]!=S[i][k]) dist++;
      if(dist == 1){
        x = i;
        count_diff++;
      }
    }
    if(count_diff > 1) continue;
    if(x != -1) score[x]++;
  }
  rep(i,N) cout << score[i] << endl;
  return 0;
}