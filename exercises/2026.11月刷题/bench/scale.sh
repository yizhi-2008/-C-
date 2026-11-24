#!/bin/bash
cd "$(dirname "$0")"
echo "size,segtree_ms,multiset_ms"
for N in 10000 30000 100000 200000; do
    python3 gen.py noeat "$N" "$N" 1 > "scale_$N.in"
    s=$(./segtree_timed  < "scale_$N.in" 2>&1 >/dev/null | grep -o '[0-9.]*')
    m=$(./multiset_timed < "scale_$N.in" 2>&1 >/dev/null | grep -o '[0-9.]*')
    echo "$N,$s,$m"
done
