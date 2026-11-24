import random
import sys

# usage: python3 gen.py <mode> <n> <m> <seed> > out
mode = sys.argv[1]
n = int(sys.argv[2])
m = int(sys.argv[3])
seed = int(sys.argv[4]) if len(sys.argv) > 4 else 1
random.seed(seed)

print(n, m)

if mode == "random":
    # 青蛙位置、舌头长度、蚊子位置、大小都随机
    for _ in range(n):
        print(random.randint(0, 10**9), random.randint(0, 10**6))
    for _ in range(m):
        print(random.randint(0, 10**9), random.randint(1, 10**6))

elif mode == "noeat":
    # 最坏情况：青蛙都在很右边，蚊子都在 0，谁也吃不到 -> 暴力每次扫全部青蛙
    for _ in range(n):
        print(10**9, 0)
    for _ in range(m):
        print(0, 1)

elif mode == "eatfirst":
    # 蚊子都能被第一只青蛙吃到 -> 暴力几乎只扫 1 次
    for i in range(n):
        print(i, 10**9)
    for _ in range(m):
        print(0, 1)

elif mode == "overlap":
    # 青蛙位置密集重叠，蚊子落点也密集
    base = 10**8
    for _ in range(n):
        print(base + random.randint(0, 10**5), random.randint(0, 10**5))
    for _ in range(m):
        print(base + random.randint(0, 10**5), random.randint(1, 10**5))

else:
    sys.exit("unknown mode")
