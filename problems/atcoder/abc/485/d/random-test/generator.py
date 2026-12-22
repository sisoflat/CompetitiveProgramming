import random

N = random.randint(1, 10)
A = [random.randint(1, 100) for _ in range(N)]
print(N)
print(*A)
