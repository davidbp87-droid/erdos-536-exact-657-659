#!/usr/bin/env python3
"""Independent verifier (stdlib only).

Checks, literally from the definition:
1. OEIS A401118 b-file copy: 656 terms, f(656)=464, steps 0/1.
2. Each claimed new value f(N) (values.csv, N>=657): witness set has
   f(N) distinct elements in [1,N], no triple with equal pairwise lcm
   (literal combinations check), and f(N)=f(N-1)+1 chaining from
   f(656)=464 -- hence exact, since f(N)<=f(N-1)+1 always.
3. Negative controls: {2,3,6} and {3,4,12} are flagged bad; a mutated
   witness (adding a known triangle) is rejected; brute force f(N)
   for N<=24 agrees with the b-file.
"""
import csv, sys
from itertools import combinations
from math import lcm

def bad_triples(s):
    return [t for t in combinations(sorted(s), 3)
            if lcm(t[0], t[1]) == lcm(t[1], t[2]) == lcm(t[2], t[0])]

def main():
    b = {}
    for line in open('b401118.txt'):
        n, v = line.split(); b[int(n)] = int(v)
    assert len(b) == 656 and b[656] == 464, (len(b), b.get(656))
    assert all(b[n] - b[n-1] in (0, 1) for n in range(2, 657))
    # brute-force control
    for N in range(1, 25):
        best = 0
        for mask in range(1 << N):
            s = [i+1 for i in range(N) if mask >> i & 1]
            if len(s) > best and not bad_triples(s):
                best = len(s)
        assert best == b[N], (N, best, b[N])
    print('b-file + brute force N<=24 OK')
    # negative controls
    assert bad_triples([2, 3, 6]) and bad_triples([3, 4, 12])
    assert not bad_triples([1, 2, 3, 4, 5])
    rows = list(csv.DictReader(open('values.csv')))
    prev_n, prev_v = 656, 464
    for r in rows:
        N, v = int(r['N']), int(r['f_N'])
        assert N == prev_n + 1 and v == prev_v + 1, (N, v, prev_n, prev_v)
        toks = open(f'witnesses/wit{N}.txt').read().split()
        k, s = int(toks[0]), list(map(int, toks[1:]))
        assert k == v == len(s) == len(set(s)), (N, k, v, len(s))
        assert all(1 <= x <= N for x in s), N
        bad = bad_triples(s)
        assert not bad, (N, bad[:3])
        # mutation control: forcing {2,3,6} into the set must be caught
        mut = sorted(set(s) | {2, 3, 6})
        assert bad_triples(mut), N
        print(f'N={N} f(N)={v} witness OK (exact by +1 chain)')
        prev_n, prev_v = N, v
    print('ALL CHECKS PASS')

if __name__ == '__main__':
    main()
