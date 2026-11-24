#!/bin/bash
cd "$(dirname "$0")"
for t in random overlap noeat eatfirst; do
    echo "===== $t ====="
    ./segtree_timed  < "t_$t.in" > "out_seg_$t.txt"
    ./multiset_timed < "t_$t.in" > "out_mul_$t.txt"
    if cmp -s "out_seg_$t.txt" "out_mul_$t.txt"; then
        echo "outputs match"
    else
        echo "OUTPUT DIFF"
    fi
done
