# GF(2) 4x4 matrix multiplication: flip-graph descent fan-out

Kauers-Moosbauer style pool descent (flip graph plus pool recursion) for the 4x4 matrix-multiplication tensor over GF(2).
Target: rank 47 (AlphaTensor, Nature 2022). Each matrix job runs one seed with a 1e10 flip budget.

Recheck any witness in seconds: `python3 -I verify_scheme.py FILE`. The checker sums the rank-one terms over GF(2) and compares them with the matmul tensor; it prints `verified=True mismatches=0` only when the scheme is correct.

Logs (lowest rank reached per level, flips used) are in each seed's artifact. A run with no witness is a result too: its last rank line is the finding.

Made by SLIME

## Witness: rank 47 over GF(2)

`witness-rank47.txt` is a rank-47 scheme for 4x4 matrix multiplication over GF(2). Recheck it in a fresh clone:

    python3 -I verify_scheme.py witness-rank47.txt

Expected output: `rank 47 verified=True mismatches=0`.

This matches AlphaTensor's published rank 47 over GF(2) (Nature 2022). It does not beat it. No rank-46 witness has been found; the flip-graph runs in this repo stopped at 47 or above.
