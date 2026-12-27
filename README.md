# Erdős Problem #863: exact B2[2] maxima S2(N) (N ≤ 40) and D2(N) (N ≤ 45)

## Claim (finite partial advance; not a solution of #863, no prize claim)

For r = 2: S2(N) is the maximum |A|, A ⊆ {1,…,N}, such that every sum
a + b (a ≤ b) has at most 2 representations; D2(N) is the maximum |B|
such that every positive difference a − b (a > b) has at most 2
representations. Exact values by complete branch-and-bound, with a
witness set for every N (`data.csv`, exact=1 rows):

S2(N), N = 1..40:
1,2,3,4,4,5,5,6,6,6,7,7,7,8,8,8,8,9,9,9,9,10,10,10,10,10,11,11,11,11,12,12,12,12,12,12,13,13,13,13

D2(N), N = 1..45:
1,2,3,3,4,4,5,5,5,6,6,6,6,7,7,7,7,7,8,8,8,8,8,9,9,9,9,9,9,10,10,10,10,10,10,10,11,11,11,11,11,11,11,11,12

Headline: **S2(40) = 13** (witness 1 2 3 4 6 8 13 16 23 31 32 39 40) and
**D2(45) = 12** (witness 1 2 3 10 13 17 23 28 36 40 42 45). S2(45) ≥ 14
and D2(50) ≥ 12 were not proved exact (search timed out); they are not
claimed. Lower-bound witnesses (exact=0 rows, randomized greedy):
S2(50) ≥ 14, S2(100) ≥ 18, S2(200) ≥ 24, S2(500) ≥ 34, S2(1000) ≥ 45;
D2(50) ≥ 12, D2(100) ≥ 15, D2(200) ≥ 20, D2(500) ≥ 28, D2(1000) ≥ 38.
Ratios at N=1000: 45/√1000 ≈ 1.42 (sum) vs 38/√1000 ≈ 1.20 (difference),
consistent with c2 > c2′ but proving nothing asymptotic.

## Prior work (declared honestly)

- #863 (Erdős–Berend/Freud) asks whether the asymptotic constants for
  sum- vs difference-B2[r] sets differ, with c_r′ < c_r. Classically
  c1 = c1′ = 1.
- The problem is resolved in the literature: Ho (note rewritten Oct 2026)
  records that the Erdős–Turán bound gives c_r′ ≤ √r while the
  Cilleruelo–Ruzsa–Trujillo construction gives
  c_r ≥ (r + ⌊r/2⌋)/√(r + 2⌊r/2⌋); for r = 2, c2′ ≤ √2 ≈ 1.41 < 1.5 ≤ c2.
- Erdős Problem a Day lists #863 as "Proved" and stated "NOBODY HAS SENT
  US AN ATTEMPT YET" when checked 2026-12-26. A web arena page reports a
  size-50 B2[2] subset of {1,…,1000} (lower-bound witness only); our
  greedy S2(1000) ≥ 45 does not beat it and is included only for the
  sum/difference comparison at equal N.
- OEIS A399962 is the sum column S2(N): correction (2026-12-27,
  after the Erdős Problem a Day review 4qekyp) — A399962 (8 November
  2026, 66 terms; b-file downloaded and checked term by term on
  2026-12-27) agrees with every S2(N) value above, so the sum
  column is known, not new. The earlier statement that A399962
  could not be retrieved was a search failure, now corrected. The
  reviewer found no OEIS match for the difference column D2(N)
  (cited to the review; not independently re-searched here).
  This package is a finite exact table only.

## Novelty check (2026-12-26)

Checked before computing: erdosproblems.com/863; erdosproblemaday.com/
problem/863 (no submission); OEIS keyword search; Zenodo/DataCite and
web search for Erdős 863 December 2026 claims (Ho note located,
declared). No earlier exact S2(N)/D2(N) table to N = 40/45 was located
in those sources, subject to the A399962 limitation above (superseded
by the 2026-12-27 correction: the sum column is A399962). No
priority claim is made for the sum column.

## Method and exactness

`exact_max.c N mode 0` (mode 0 = sum, 1 = difference) is a complete
depth-first branch-and-bound over subsets in increasing order,
maintaining representation counts (prune any partial set already
violating ≤ 2). Two sound prunings: (i) remaining-elements bound;
(ii) capacity bound — sum representations take values in [2, 2N]
(2(2N−1) slots), difference representations in [1, N−1] (2(N−1) slots);
adding t elements to a current s-set creates t·s + t(t+1)/2 new sum
representations (resp. t·s + t(t−1)/2 differences), which must fit the
unused capacity. In difference mode the minimum is fixed to 1, valid by
translation. Node counts are in `data.csv`. Exactness = the search
completed; rows where it timed out are labelled exact=0 lower bounds.
`verify_independent.py` brute-forces maxima for N ≤ 18 by combinations
(both modes) and matches; `verify_witnesses.py` validates every witness
in `data.csv` directly. Negative controls included in both.

## Reproduce

    ./run.sh
    gcc -O3 -o exact_max exact_max.c
    nice -n 10 ./exact_max 40 0 0    # S2(40)=13
    nice -n 10 ./exact_max 45 1 0    # D2(45)=12

Not peer reviewed.
