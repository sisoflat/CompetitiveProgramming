---
tags:
  - dfs
  - library
  - assisted
  - combinatorics
---

# 考察

# 解法

# 反省


# 旧環境のメモ

nCkの実装パターンでnが10^9超えてくるけどkが10^6とかならn*(n-1)*,,,*(n-k+1)*(k!)^-1みたいな実装をしないとMODを超えるからダメ。
factやinv_fact作っておくの毎回めんどくさいからライブラリ化しても良いかも
