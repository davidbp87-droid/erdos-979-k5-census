# Erdős problem #979, exponent k = 5 — exact census below 10^13

## Claim (finite, exact)
Let U5(n) be the number of unordered representations
n = p1^5 + p2^5 + p3^5 + p4^5 + p5^5 with primes p1 ≤ … ≤ p5.
Exhaustive enumeration of all 19,885,554 tuples with sum < 10^13 gives:

- exactly 19,881,364 integers n < 10^13 with U5(n) = 1,
  2,092 with U5(n) = 2, and 2 with U5(n) = 3; none with U5(n) ≥ 4;
- least n with U5(n) ≥ 2 is 2,250,298,051;
- least n with U5(n) ≥ 3 is 876,639,080,351, with representations
  (23,107,131,181,229), (41,71,163,167,229), (53,59,151,181,227);
- the only other triple below 10^13 is 9,890,396,229,557, with
  representations (97,167,239,281,373), (107,149,257,271,373),
  (131,149,191,337,349);
- hence the least n with U5(n) ≥ 4, if it exists, is ≥ 10^13.

Data: `data/census_1e13.txt` (and `data/census_1e12.txt`).

## Prior work / honesty
Problem #979 (is limsup f_k(n) = ∞ for every k ≥ 2?) is open for k ≥ 4 and
**not untouched**: k = 2 is Erdős 1937, k = 3 is claimed proved (2026), and
k = 4 has an Erdős Problem a Day working report (July 2026) and a PARTIAL
submission (December 2026) with a census to 10^17. OEIS A385316/A401035
concern three prime cubes. No k = 5 census or least-multiplicity values were
located in searches on 2026-12-26 of OEIS, Zenodo/DataCite, Erdős Problem a
Day, or December 2026 claims; that is a search result, not a priority proof.
This is finite data only: it does not decide unboundedness for k = 5 and is
not prize-eligible.

## Method and verification
- `code/census.c` enumerates all prime 5-tuples with sum < X, sorts the sums,
  and reports the histogram, least values, and all n with multiplicity ≥ 3.
- `code/verify.py` (stdlib only) independently recomputes the census below
  10^12 in pure Python and agrees exactly (histogram {1: 3274766, 2: 557,
  3: 1}); it also enumerates all representations of both triple values and
  of the least values by recursion and checks the counts.
- Negative control: altering one histogram entry makes the checker fail
  (`logs/negative_control.log`).

## Reproduce
```
gcc -O2 -o census code/census.c
nice -n 10 ./census 10000000000000   # main census
nice -n 10 ./census 1000000000000    # smaller census used by the checker
nice -n 10 python3 code/verify.py    # prints PASS
```

## Disclosure
Produced with AI assistance (Muse (Meta) Spark 1.3) under the direction of
David Balsa, who authorised the work and did not personally check the
mathematics. Not peer reviewed.
