---
tags: [math,modular-arithmetic]
---
# メモ

## 解法

$a,b,c$が相異なるので、$a>b$である必要があり（そうでないと$a=c$となる）  
$b$を一つ定めると、$b+1 \le a \le N$となる範囲は$a,b,c$の組み合わせとして
成り立ちそうで、その個数は$N-b$となる。  
ただし$a=nb$の場合成り立たないのでその数を引く必要があり
$\lfloor N/b \rfloor - 1$個引く。

結局下の式を求めれば良いことがわかる。  
$$\sum_{b=2}^{N}(N - b - (\lfloor N/b \rfloor-1))$$
  
ただし$b \le 10^{12}$であるためそのままはできない。ここで
$$
(N+1)(N-1) - \left(\frac{N(N+1)}{2}-1\right)
+ \sum_{b=2}^N  \left\lfloor \frac{N}{b} \right\rfloor
$$
と変形することができ、あとは第3項だけどうにかできればよい。  

まず $\lfloor\sqrt{N}\rfloor +1 \le b$ の範囲については、
$\left\lfloor\frac{N}{b}\right\rfloor < \sqrt{N}$となるため、
取る値の種類は$\sqrt{N}-1$種類となる。

ここで$\left\lfloor\frac{N}{b}\right\rfloor = k$ とすると、
そうなる範囲が次のように求まる。  
$1 \le k \le \sqrt{N}-1$  
$k \le \frac{N}{b} < k+1$  
$\left\lfloor\frac{N}{k+1}\right\rfloor + 1 \le b \le \left\lfloor\frac{N}{k}\right\rfloor$  
あとは各$b$について
$k\left(\left\lfloor\frac{N}{k}\right\rfloor - \left\lfloor\frac{N}{k+1}\right\rfloor)\right)$
を求めれば良い。

残りの範囲は$1 \le b \le \sqrt{N}$だが、これは普通に個別に計算していけば間に合う。

## 反省

これ計算ミスと、整数への変換がすんごいミスする。  
floorと不等式のイコールがつくかつかないかどうかの境界がとっても混乱して嫌  
慣れていきたいねぇ