# Submission — Erdős problem #979, exponent k = 5 (finite exact census)

Claim (partial result, exact finite computation): for U5(n), the number of
unordered representations of n as a sum of five fifth powers of primes,
exhaustive enumeration below 10^13 (19,885,554 tuples) gives 19,881,364
integers with U5(n) = 1, 2,092 with U5(n) = 2, exactly 2 with U5(n) = 3
(n = 876,639,080,351 and n = 9,890,396,229,557, representations listed in the
README), and none with U5(n) ≥ 4. Least n with U5(n) ≥ 2 is 2,250,298,051;
least with U5(n) ≥ 3 is 876,639,080,351. This does not decide whether
limsup U5(n) = ∞.

Prior work declared: k = 4 census to 10^17 (Erdős Problem a Day PARTIAL,
December 2026); OEIS A385316/A401035 concern three prime cubes. Novelty
checks (2026-12-26): OEIS, Zenodo/DataCite, Erdős Problem a Day, December
2026 claims — no k = 5 census located. Not a priority proof.

Tools: AI assistance by Muse (Meta) Spark 1.3 wrote and ran the code and
checks (C enumeration/sort; independent pure-Python census below 10^12 and
representation enumeration). I authorised this work and did not personally
check the mathematics. Not peer reviewed.

Publication consent: yes.

Signed: David Balsa <davidbp87@gmail.com>
