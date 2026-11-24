#!/bin/bash
cd "$(dirname "$0")"

# 最坏情况构造：所有青蛙在 1e9、舌头长度 0；所有蚊子落在 0。
# 没有任何青蛙能吃到蚊子 => 暴力版每次询问都必须扫完 n 只青蛙 => O(n*m)
run_min() {
    local exe=$1 infile=$2 reps=$3
    local best=999999999
    local t
    for ((i = 0; i < reps; i++)); do
        t=$(timeout 180 "$exe" < "$infile" 2>&1 >/dev/null | grep -o '[0-9.]*' | head -1)
        if [ -z "$t" ]; then
            echo "TIMEOUT"
            return
        fi
        if awk "BEGIN{exit !($t < $best)}"; then
            best=$t
        fi
    done
    echo "$best"
}

echo "n=m,segtree_ms,multiset_ms"
for N in 20000 50000 100000; do
    python3 gen.py noeat "$N" "$N" 1 > "w_$N.in"
    s=$(run_min ./segtree_timed "w_$N.in" 3)
    m=$(run_min ./multiset_timed "w_$N.in" 3)
    echo "$N,$s,$m"
done

# 最大规模单独跑一次（比较慢，给足超时）
N=200000
python3 gen.py noeat "$N" "$N" 1 > "w_$N.in"
s=$(run_min ./segtree_timed "w_$N.in" 2)
m=$(run_min ./multiset_timed "w_$N.in" 1)
echo "$N,$s,$m"
