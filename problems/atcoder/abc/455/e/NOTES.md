---
tags: [prefix-sum, inclusion-exclusion-principle, assisted, review]
---

# 考察

Aの個数とBの個数、Cの個数がそれぞれ違うというのは、
全体の個数 - cnt(A)==cnt(B)となる個数 - cnt(B)==cnt(C)となる個数 - cnt(C)==cnt(A)となる個数 + 2 \* cnt(a) == cnt(B) == cnt(C)となる個数
となる。
cnt(A)==cnt(B)となる個数はSA[r] - SA[l] == SB[r] - SB[l]となる個数であるが、
SA[r] - SB[r] = SA[l] - SB[l]と言い換えることができ、f(x)=SA[x]-SB[x]とするとf(r) = f(l)になる。
あとは各rに対して、f(r)と同じ値になるf(l)の個数を用意できればよく、mapに値ごとに個数を集計しておけばよい。

# 解法

# 反省
