#include <bits/stdc++.h>
using namespace std;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
using ll = long long;

struct Sieve {
  int n;
  vector<int> f, primes;
  Sieve(int n=1):n(n), f(n+1) {
    f[0] = f[1] = -1;
    for (ll i = 2; i <= n; ++i) {
      if (f[i]) continue;
      primes.push_back(i);
      f[i] = i;
      for (ll j = i*i; j <= n; j += i) {
        if (!f[j]) f[j] = i;
      }
    }
  }
};

int main() {
  string s;
  cin>>s;

  auto f = [](string s)->string{
    char c='a';
    map<char,char> m;
    string nom_s="";
    rep(i,s.length()){
      if(m.contains(s[i])){
        nom_s+=m[s[i]];
      }else{
        m[s[i]]=c;
        nom_s+=c;
        c++;
      }
    }
    return nom_s;
  };

  int p=-1;
  Sieve sieve(1e7);
  for(int prime:sieve.primes){
    if(f(s)==f(to_string(prime))){
      p=prime;
      break;
    }
  }
  cout<<p;

  return 0;
}