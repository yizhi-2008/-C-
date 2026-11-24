#!/bin/bash
cd "$(dirname "$0")"

# ===== 手工构造的最坏情况 =====
# n = m = 200000
# 所有青蛙都在坐标 1e9，舌头长度 0
# 所有蚊子都落在坐标 0
# => 任何蚊子都吃不到，暴力版每次询问都要把 n 只青蛙从头扫到尾
# => 暴力版严格 O(n*m) = 4e10 次判断，这是该循环能达到的最大工作量
N=200000
python3 - "$N" > worst.in <<'PY'
import sys
n = int(sys.argv[1])
m = n
out = [f"{n} {m}"]
out += ["1000000000 0"] * n
out += ["0 1"] * m
sys.stdout.write("\n".join(out) + "\n")
PY

echo "worst case: n = m = $N  (all frogs unreachable, all mosquitoes at 0)"
echo
echo "run,segtree_ms,multiset_ms"
for i in 1 2 3; do
    s=$(./segtree_timed  < worst.in 2>&1 >/dev/null | grep -o '[0-9.]*')
    m=$(./multiset_timed < worst.in 2>&1 >/dev/null | grep -o '[0-9.]*')
    echo "$i,$s,$m"
done

# 顺便确认两版输出一致
./segtree_timed  < worst.in > worst_seg.out 2>/dev/null
./multiset_timed < worst.in > worst_mul.out 2>/dev/null
cmp -s worst_seg.out worst_mul.out && echo && echo "outputs match" || echo "OUTPUT DIFF"
