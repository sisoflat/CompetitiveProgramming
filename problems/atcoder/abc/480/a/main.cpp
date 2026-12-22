#include <bits/stdc++.h>
using namespace std;

int main() {
  vector<vector<char>> c(2,vector<char>(2));
  scanf("%c%c\n%c%c",&c.at(0).at(0),&c.at(0).at(1),&c.at(1).at(0),&c.at(1).at(1));
  bool f = false;


  for (int i = 0; i < 2; i++){
    for (int j = 0; j < 2; j++){
      if(c.at(i).at(j)=='A'){
        if(c.at(i).at((j+1)%2)=='D' || c.at((i+1)%2).at(j)=='D')
          f = true;
      }
    }
  }
  if(f)
    cout<<"Yes";
  else
    cout<<"No";
  
  return 0;
}