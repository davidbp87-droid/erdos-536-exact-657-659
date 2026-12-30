# Erdős #536 — exact values f(657)=465, f(658)=466, f(659)=467

Partial (finite) result. This does **not** solve Erdős problem #536,
does not improve any asymptotic bound, and carries no prize
(teorth: open, prize "no"). Recent claims that f(N)=o(N) (Wang;
Wijaya, Zenodo 25177753) are neither used nor assessed here.

## Statement

f(N) is the largest size of A ⊆ {1,…,N} with no three distinct
a,b,c ∈ A such that lcm(a,b) = lcm(b,c) = lcm(a,c).
Erdős #536 asks for an estimate of f(N), in particular whether
f(N) = o(N). (OEIS A401118.)

## Prior frontier

OEIS A401118 (Mark Ma, 15 Oct 2026): exact values for N ≤ 656,
computed with two ILP solvers (SCIP and HiGHS, agreeing);
f(656) = 464. The b-file is reproduced here as `b401118.txt`
(accessed 2026-12-30) and its Links were inspected (see NOVELTY.md).
EPAD submission 8pcnlt (VERIFIED as computation, not new, reviewed
2026-12-25) recomputed N ≤ 160 and N = 200, 250, 300 only.
Zenodo 25701198 (2026-12-28, "Wave 6") gives explicit lower-bound
witnesses at N = 800…2000 (e.g. a 566-element set in [800] in the
file, tabled as 564), but no exact values beyond 656.

## Result

Exact values extending A401118 by three terms:

| N | f(N) | witness |
|---|------|---------|
| 657 | 465 | witnesses/wit657.txt |
| 658 | 466 | witnesses/wit658.txt |
| 659 | 467 | witnesses/wit659.txt |

Exactness argument: f is non-decreasing and f(N) ≤ f(N−1)+1
(removing N from an optimal set in [N] leaves a valid set in [N−1]).
Each witness is a valid set of size f(N−1)+1 chaining from the OEIS
value f(656)=464, so f(N) ≥ f(N−1)+1, hence equality. No solver
optimality proof is needed for these three terms; exactness rests
on the OEIS endpoint f(656)=464 plus the explicit witnesses.

Not claimed: f(660) ∈ {467,468} (a 467-witness in [660] was found;
468 was not found by annealing, which is not a proof of absence,
and a SAT decision attempt is reported in NOVELTY.md), and nothing
for N ≥ 660 or asymptotically.

## Method

Simulated annealing (`anneal536.c`, nice -n 10) on
score = |A| − pen·(#bad triples), pen ∈ {1.8,…,3.0}, 40–60M flips
per attempt, initialised from the previous witness plus the new
element (log in `seq.log`). Triangle enumeration in the annealer:
pairs (i,j), L=lcm(i,j), k|L, k>j, lcm(i,k)=lcm(j,k)=L; this
enumeration was checked against literal combinations for N ≤ 100.
Plain MILP (scipy/HiGHS) was tried first and did not close N=650
in 120 s (incumbent 410 vs f(650)=459); it reproduced OEIS at
N=100, 200, 300 (76, 146, 218). The +1-chain argument above is
what makes the three new terms exact without an optimality proof.

## Verification (adversarial, two implementations)

- `verify.py` (stdlib only): b-file sanity (656 terms, f(656)=464,
  steps 0/1), brute-force f(N) for N ≤ 24 against the b-file,
  literal combinations check of every witness (0 bad triples),
  +1-chain exactness, negative controls ({2,3,6}, {3,4,12} flagged;
  forcing {2,3,6} into each witness is caught).
- `verify2.c` (independent enumeration: pairs (a,b), c|L=lcm(a,b)):
  0 bad triples in each witness; control {2,3,6} detected.
- `run_tests.sh` runs both plus `sha256sum -c SHA256SUMS`;
  clean-copy tested.

## Authorship and disclosure

David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Produced by Muse (Meta), model Spark 1.3, under David Balsa's
authorisation; David authorised the work and did not personally
check the mathematics. Not peer reviewed.
