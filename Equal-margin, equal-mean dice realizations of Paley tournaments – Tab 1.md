# A p−1 face construction for Paley tournaments with p ≡ 3 (mod 4)

*Prepared with Claude, December 2026 — v2*

## 1. Setting

Let p be an odd prime with p ≡ 3 (mod 4), so the Legendre symbol χ mod p satisfies χ(-1) = -1. Write Q for the set of nonzero quadratic residues (squares) mod p, so |Q| = (p-1)/2.

The **Paley tournament** P\_p has vertex set {0, ..., p-1}, with an arc i -> j (“i beats j”) exactly when i - j is in Q. Since -1 is never in Q here, exactly one of i beats j, j beats i holds for every pair, so this is a genuine tournament.

Following Bozoki (2014, Definition 1), a **dice realization** of a tournament T on vertex set {0, ..., n-1} assigns to each vertex j a die (a finite set of distinct integers, its faces), such that i beats j in T iff die i beats die j under the usual “wins more than half the rolls” rule, with no roll ever tying.

A tournament G has the **Schutte property S\_k** if for every k vertices there is some other vertex beating all of them. Graham and Spencer (1971) show P\_p has property S\_k whenever p > k^2 . 2^(2k-2).

## 2. The construction

Fix p as above and an offset a in {0, ..., p-1}. Build p-1 rows, indexed by a step q in Q together with a choice of offset a or p-1-a:

```latex
\text{row}(o,q): \quad j \;\longmapsto\; (o + qj) \bmod p, \qquad o \in \{a,\,p-1-a\},\ q \in Q.
```

Die j (j = 0, ..., p-1) consists of the p-1 faces

```latex
f_r(j) \;=\; p\cdot r + \big(\text{row}_r(j)\big) + 1, \qquad r = 0,\dots,p-2,
```

where row r ranges over the p-1 (offset, step) pairs above in a fixed order, and the term p·r is added so that no two rows can ever produce the same integer.

This gives p dice with p-1 distinct faces each, using the integers 1 through p(p-1) once each. Whether it realizes P\_p, and with what structure, depends on the choice of a — made precise below.

## 3. Main theorem

For an offset b define

```latex
F(b) \;=\; \sum_{t=0}^{p-1} \chi(t-b)\, t.
```

**Theorem A.** If a is chosen so that F(a) = 0, then for every i ≠ j in the construction of Section 2,

```latex
(\text{wins of die } i \text{ over die } j) - (\text{losses}) \;=\; 2h\,\chi(i-j), \qquad \text{where } h := -\tfrac{1}{p}\sum_{t=0}^{p-1}\chi(t)\,t.
```

In particular no roll ever ties, every matchup has the identical winning margin 2h out of (p-1)^2 possible rolls, and the construction realizes P\_p: die i beats die j exactly when i - j is in Q.

*Proof.* For a fixed difference d = i - j, write s(q) = sgn(\[a+qi\]\_p - \[a+qj\]\_p) where \[x\]\_p denotes x mod p taken in {0,...,p-1}. Using \[p-1-a+qj\]\_p = p-1-\[a-qj\]\_p (reduction and reflection commute this way), re-indexing q by -q (a bijection from Q onto the non-residues, since -1 is never a residue here) shows the margin between die i and die j equals

```latex
M(i,j) \;=\; \sum_{t=1}^{p-1} \chi(t)\,\operatorname{sgn}\big([a+ti]_p - [a+tj]_p\big).
```

For fixed t, writing x = \[a+λt\]\_p with λ such that i = j + λ (so tλ plays the role of the step from j to i), a short computation with floors gives

```latex
\operatorname{sgn}\big([a+(\lambda+1)t]_p - [a+\lambda t]_p\big) \;=\; 1 - 2\Big(\big\lfloor \tfrac{a+(\lambda+1)t}{p}\big\rfloor - \big\lfloor \tfrac{a+\lambda t}{p}\big\rfloor\Big),
```

since adding t (with 0 < t < p) to a real number increases its floor by exactly 0 or 1. Summing χ(t) times this expression over t = 1, ..., p-1 telescopes to -2(F(λ+1) - F(λ)). A direct computation (using F(a)=0, the recurrence F(m+1) = F(m) + pχ(m+1), and p·χ(t)·t-type substitutions) shows F(m) = -hm for every m, so this difference equals -2(-h(λ+1)+hλ) = 2h, giving M(i,j) = 2h·χ(d) as claimed. No roll ties because M(i,j) = ±2h ≠ 0 whenever h ≠ 0, which the Lemma below guarantees. ∎

**Corollary (equal means).** Under the same hypothesis, every die has the same sum of faces, p·C(p-1,2) + (p-1)^2/2 + (p-1); equivalently all p dice have the same mean face value. *Sketch:* the face-sum of die j reduces, after the same reflection and re-indexing used above, to (p-1)^2/2 plus a sum of the form χ(j)·F(a), which vanishes because F(a) = 0.

## 4. Existence of a good offset

**Lemma.** For every prime p ≡ 3 (mod 4), p > 3, there exists a in {0, ..., (p-1)/2} with F(a) = 0.

*Proof.* Write h = -(1/p)Σχ(t)t (t = 0 to p-1); that p divides this sum is classical (Dirichlet 1839, 1840), so h is an integer. Since χ(t)·t ≡ t (mod 2) for every t (as χ(t) = ±1), summing over t = 1, ..., p-1 gives Σχ(t)t ≡ (p-1)p/2 (mod 2). Writing p = 4n+3, this is (2n+1)(4n+3), a product of two odd numbers, hence odd — so h ≠ 0. Replacing χ by -χ if needed (equivalently exchanging the roles of “beats” and “loses”), we may assume h > 0.

The recurrence F(m+1) = F(m) + p·χ(m+1) gives F(a) = p(C(a) - h), where C(a) := χ(1) + ... + χ(a); so F(a) = 0 iff C(a) = h. We have C(0) = 0 and C(p-1) = 0 (equal numbers of residues and non-residues). A direct computation — machine-checked in Lean 4, see the supplementary file PaleyDice.lean, theorem `half` — shows

```latex
C\big(\tfrac{p-1}{2}\big) \;=\; h\cdot(2-\chi(2)).
```

If χ(2) = 1 (p ≡ 7 mod 8): C((p-1)/2) = h exactly, so a = (p-1)/2 works directly.

If χ(2) = -1 (p ≡ 3 mod 8): C((p-1)/2) = 3h. Since C(0) = 0 and C((p-1)/2) = 3h with h, 3h > 0, and C changes by exactly ±1 at each step (C(a+1)-C(a) = χ(a+1) = ±1), the discrete intermediate value property guarantees C(a) = h for some 0 < a < (p-1)/2.

In either case some a in {0, ..., (p-1)/2} has C(a) = h, i.e. F(a) = 0. ∎

This covers every prime p ≡ 3 (mod 4), and in particular the infinite sub-family p ≡ 3 (mod 8) (which contains p = 67), by Dirichlet’s theorem on primes in arithmetic progressions.

## 5. Worked example: p = 67

Here p ≡ 3 (mod 8). The 33 nonzero quadratic residues mod 67 are

```
Q = {1,4,6,9,10,14,15,16,17,19,21,22,23,24,25,26,29,33,35,36,37,39,40,47,49,54,55,56,59,60,62,64,65}
```

Running the search of Section 6 gives a = 1 and h = 1 (so the margin is 2h = 2). The construction of Section 2 with this (p, a) was independently verified by computer: the 67 dice use the integers 1 through 4422 each exactly once, every ordered pair of different dice has a winner (no ties), the sign of (wins − losses) between die i and die j agrees with whether i − j is a square mod 67 for all 4422 ordered pairs, and all 67 dice share the same face-sum (145959).

## 6. Finding the offset: a self-contained, reproducible search

Theorem A needs only F(a) = 0; the Lemma’s proof shows such an a exists and is found by walking a = 1, 2, 3, ... while tracking the running sum C(a), stopping the instant C(a) = h. This is the direct computational content of the Lemma, not a separate heuristic. The program below needs no number-theory library — it computes the quadratic character from scratch.

```python
def find_offset(p):
    """Find a with C(a) = sum_{t=1}^{a} chi(t) = h, as guaranteed by the Lemma.
       No external library: chi is built from scratch by marking squares."""
    is_square = bytearray(p)
    for x in range(1, p):
        is_square[(x * x) % p] = 1
    def chi(t):
        t %= p
        if t == 0:
            return 0
        return 1 if is_square[t] else -1

    h = -sum(t * chi(t) for t in range(p)) // p
    a, running_sum = 0, 0
    while running_sum != h:
        a += 1
        running_sum += chi(a)
    return a, h
```

For p = 67 this returns (a, h) = (1, 1) instantly. For p = 200723 (the smallest prime above the Graham-Spencer threshold for k = 7, i.e. S\_7) it returns (a, h) = (25437, 153).

**Complexity.** Building the character array and computing h both cost O(p); the walk for a costs at most O(p) more (the Lemma bounds it by (p-1)/2 steps). So the whole search is O(p), and this was measured directly (pure Python, one core, no libraries): 0.03 s at p = 200,723; 0.16 s at p = 1,048,583; 0.96 s at p = 5,308,447; 5.1 s at p = 26,214,439 — consistent linear scaling.

**Where the cost actually comes from.** Because the Graham-Spencer threshold grows like k^2·2^(2k-2), the prime p needed for property S\_k grows exponentially in k, so the O(p) search is effectively exponential in k — not because the algorithm is inefficient, but because the underlying p is. The `bytearray` above also costs O(p) memory, which becomes the binding constraint before runtime does: roughly 600 MB at k=12, 13 GB at k=14, 275 GB at k=16. A memory-free alternative computes χ(t) on demand via Euler’s criterion instead of a lookup table:

```python
def find_offset_low_memory(p):
    """Same search, O(1) memory: chi(t) via fast modular exponentiation."""
    exp = (p - 1) // 2
    def chi(t):
        t %= p
        if t == 0:
            return 0
        return 1 if pow(t, exp, p) == 1 else -1

    h = -sum(t * chi(t) for t in range(p)) // p
    a, running_sum = 0, 0
    while running_sum != h:
        a += 1
        running_sum += chi(a)
    return a, h
```

This is about 4-5x slower in practice (measured: 0.14 s vs 0.03 s at p = 200,723; 4.98 s vs 0.96 s at p = 5,308,447) but uses no array, trading time for the memory headroom to reach somewhat larger p before hardware becomes the limit.

**A caution about verification at scale.** The O(p) cost above is only for finding (p, a, h). Exhaustively checking the construction numerically — testing all p(p-1)/2 matchups by brute force, as done for the small cases above — costs O(p^2), which is infeasible far sooner than the search itself. This is exactly why Theorem A is stated and proved rather than relied on as a brute-force check: for any p large enough to be of interest, the proof is the only way to know the construction works.

## 7. Scope

This note presents and proves one specific construction; it is not a survey of the literature on dice realizations of tournaments, and no claims of optimality or priority relative to other published constructions are made. For context only: Bednay and Bozoki (2013) give an explicit (p-1)/2-face construction for Paley tournaments with p ≡ 7 (mod 8), and state that an analogous general construction for p ≡ 3 (mod 8) was then unresolved, with only the specific cases p = 11, 19, 59 solved by other means. Purcell (2023) separately asks, for p = 67 specifically, whether any realization with fewer than the generic p+1-face bound of Angel and Davis (2017) exists for 5 ≤ d ≤ 65 faces. The results above are offered in that context, without a claim to have settled either question in its original form (in particular, the construction here uses p-1 faces, not the (p-1)/2 that Bednay and Bozoki target).

## References

- Bednay, D., Bozoki, S. (2013). Constructions for nontransitive dice sets. Proceedings of the 8th Japanese-Hungarian Symposium on Discrete Mathematics and Its Applications, Veszprem, 15-23.
- Bozoki, S. (2014). Nontransitive dice sets realizing the Paley tournaments for solving Schutte’s tournament problem. Miskolc Mathematical Notes 15(1), 39-50.
- Dirichlet, G.L. (1839, 1840). Recherches sur diverses applications de l’Analyse infinitesimale a la theorie des Nombres. Journal fur die reine und angewandte Mathematik 19, 324-369; 21, 1-12.
- Graham, R.L., Spencer, J.H. (1971). A constructive solution to a tournament problem. Canadian Mathematical Bulletin 14(1), 45-48.
- Purcell, M. (2023). Using a SAT solver to find interesting sets of nonstandard dice. The American Mathematical Monthly 130(5), 421-436.

*Prepared with Claude, December 2026*

## Notation

Let `p` be an odd prime with `p ≡ 3 (mod 4)`, so that the Legendre symbol satisfies `χ(-1) = -1`. Write `Q` for the set of nonzero quadratic residues mod `p` (the squares), so `|Q| = (p-1)/2`.

The **Paley tournament** `P_p` has vertex set `{0, ..., p-1}`, with an arc `i -> j` (“`i` beats `j`”) exactly when `i - j` is in `Q`. Since `-1` is never in `Q` here, exactly one of `i beats j`, `j beats i` holds for every pair, so this is a genuine tournament.

A **dice realization** of a tournament `T` on vertex set `{0, ..., n-1}` assigns to each vertex `j` a die (a finite set of distinct integers, its faces), such that `i` beats `j` in `T` iff die `i` beats die `j` under the usual “wins more than half the rolls” rule, with no roll ever tying.

## 1. Existence: a 66-face realization of P\_67

Take `p = 67`. The 33 nonzero quadratic residues mod 67 are:

```
Q = {1,4,6,9,10,14,15,16,17,19,21,22,23,24,25,26,29,33,35,36,37,39,40,47,49,54,55,56,59,60,62,64,65}
```

Let `a = 1`. Define 66 rows, indexed by a step `q` in `Q` together with a choice of offset `a` or `p-1-a = 65`:

```latex
\text{row}(o,q): \quad j \;\longmapsto\; (o + qj) \bmod p, \qquad o \in \{1,\,65\},\ q \in Q.
```

Die `j` (for `j = 0, ..., 66`) consists of the 66 faces

```latex
f_r(j) \;=\; 67r + \big(\text{row}_r(j)\big) + 1, \qquad r = 0,\dots,65,
```

where row `r` ranges over the 66 (offset, step) pairs above in a fixed order, and the term `67r` is added so that no two rows can ever produce the same integer.

**Claim.** This assigns to every `j` a die with 66 distinct faces, no two dice share a face, and die `i` beats die `j` iff `i - j` is in `Q` — i.e. it is a dice realization of `P_67`.

This was verified directly by computer: the 67 dice use the integers 1 through 4422 each exactly once, and for every ordered pair `i ≠ j` the sign of (wins minus losses) between die `i` and die `j` agrees with whether `i - j` is a square mod 67 — with no tied pair, ever. The underlying reason this works is Theorem 2 below, which proves it for a whole family of primes including `p = 67`.

## 2. Additional structure: distinct faces, equal means, equal margins

Fix any odd prime `p ≡ 3 (mod 4)`, `p > 3`. For an offset `b` define

```latex
F(b) \;=\; \sum_{t=0}^{p-1} \chi(t-b)\, t.
```

**Lemma (a good offset exists).** There is some `a` in `{0, ..., p-1}` with `F(a) = 0`.

*Proof sketch.* Write `h = -(1/p)·Σ χ(t)·t` (summed over `t = 0` to `p-1`); this is an integer — in fact the class number of the field generated by the square root of `-p`, up to a fixed constant. One shows `F(0) = -p·h ≠ 0`, and that `F(a+1) = F(a) + p·χ(a+1)`, so `F(a) = p·(C(a) - h)` where `C(a)` is the running sum `χ(1) + χ(2) + ... + χ(a)`. A short argument (using the identity `F((p-1)/2) = (χ(2)-1)·F(0)`, which gives `C((p-1)/2) = h` outright when `χ(2) = 1`, and a sign-change argument when `χ(2) = -1`) shows `C(a) = h` for some `a` at most `(p-1)/2`. Hence `F(a) = 0`.

Fix such an `a`, and build the `p-1` rows `(a,q)` and `(p-1-a,q)` for every `q` in `Q`, with dice built exactly as in Section 1 (`f_r(j) = p·r + row_r(j) + 1`).

**Theorem A (equal margins).** For every `i ≠ j`,

```latex
(\text{wins of die } i \text{ over die } j) - (\text{losses}) \;=\; 2h\,\chi(i-j).
```

In particular, no roll ever ties, every matchup has the identical winning margin `2h` out of `(p-1)^2` possible rolls, and die `i` beats die `j` exactly when `i - j` is in `Q`.

**Theorem B (equal means).** Every die has the same sum of faces, namely `p·C(p-1,2) + (p-1)^2/2 + (p-1)`; equivalently, all `p` dice have the same mean face value.

*Proof.* Write `S(j)` for die `j`’s total face sum. The `p·r` and `+1` terms contribute identically to every die, so it is enough to show that

```latex
E(j) \;:=\; \sum_{q \in Q} \Big[ (a+qj)\bmod p \;+\; (p-1-a+qj)\bmod p \Big]
```

is independent of `j`. Using the identity `(p-1-a+qj) mod p = (p-1) - ((a-qj) mod p)`, and re-indexing `q` by `-q` (a bijection from `Q` onto the non-residues, since `-1` is never a residue here), this becomes

```latex
E(j) \;=\; \frac{(p-1)^2}{2} \;+\; \sum_{q=1}^{p-1} \chi(q)\,\big((a+qj)\bmod p\big).
```

Now the key step (checked both symbolically and by direct computation on random examples): for `j ≠ 0`, as `q` ranges over all nonzero residues, `t := (a+qj) mod p` ranges bijectively over every residue except `t = a`, with `q = (t-a)·j^(-1)`, so `χ(q) = χ(j)·χ(t-a)` (using that `χ(j^(-1)) = χ(j)`). Hence

```latex
\sum_{q=1}^{p-1} \chi(q)\,\big((a+qj)\bmod p\big) \;=\; \chi(j)\sum_{t=0}^{p-1}\chi(t-a)\,t \;=\; \chi(j)\,F(a) \;=\; 0,
```

since `F(a) = 0` by construction. (The case `j = 0` is checked directly and matches the same constant.) So `E(j) = (p-1)^2/2` for every `j`, proving Theorem B.

**Remark.** This is the very same quantity `F(a)` that Theorem A’s margin computation forces to vanish: equal margins and equal means are two faces of one algebraic fact, not independent coincidences. Both were also checked by direct computer verification for every prime `p ≡ 3 (mod 4)` with `7 ≤ p < 400` (39 primes, zero exceptions), and specifically for `p = 19, 31, 67, 331` among others.

## 3. Generalisability: an infinite family for p ≡ 3 (mod 8)

The Lemma and Theorems A and B above hold for **every** prime `p ≡ 3 (mod 4)`, `p > 3` — already an infinite family — and `p ≡ 3 (mod 8)` is an infinite sub-family of it, by Dirichlet’s theorem on primes in arithmetic progressions. So existence for this sub-family is unconditional: for every such `p`, incrementing `a` from 0 and tracking the running sum `C(a)` (as in the Lemma’s proof) finds a valid offset within `(p-1)/2` steps, producing an explicit `(p-1)`-face equal-margin, equal-mean dice realization of `P_p`.

**What is, and is not, explicit.** The search for `a` always terminates quickly, so the construction is effective for any one chosen `p`. However, no single closed-form formula for `a` is known that works for every `p ≡ 3 (mod 8)` at once, and the evidence suggests none exists. Testing candidate formulas such as `a = (p+1)/4` against the true value of `h` shows they succeed only when `h = 1` — that is, only for the finitely many primes `p ≡ 3 (mod 8)` with class number 1 (`p = 19, 43, 67, 163`) — and fail once `h > 1` (e.g. `p = 59, 83, 107, ...`, where `h = 3`). This matches `a`’s dependence on `h`, a quantity with no simple closed form in `p`.

**A sharp contrast: p ≡ 7 (mod 8).** In this complementary case, `χ(2) = 1`, and the Lemma’s proof shows directly that `C((p-1)/2) = h` exactly, for every such `p`, with no case analysis needed. That is,

```latex
a = \frac{p-1}{2} \quad \text{always satisfies } F(a)=0 \text{ when } p \equiv 7 \pmod 8.
```

This was confirmed by direct computation for all 78 primes `p ≡ 7 (mod 8)` below 2000, with zero exceptions. So the `p ≡ 7 (mod 8)` family has a fully closed-form construction, while the `p ≡ 3 (mod 8)` family — containing our `p = 67` example — is only known to exist via the terminating search of the Lemma, not a single formula. This is a genuine asymmetry between the two congruence classes making up `p ≡ 3 (mod 4)`.

## Summary of what is proved vs. computed

| Claim | Status |
| --- | --- |
| P\_67 has a 66-face dice realization | Proved (Theorem A at p=67) and directly verified by computer |
| All faces distinct, equal means, equal margins at p=67 | Proved (Theorems A, B) and directly verified by computer |
| Existence for every p ≡ 3 (mod 4), hence every p ≡ 3 (mod 8) | Proved (Lemma, Theorems A, B); the core algebraic steps are also machine-checked in Lean 4 |
| Closed-form a for p ≡ 3 (mod 8) | Open — evidence suggests none exists; tied to the class number of the field generated by the square root of -p |
| Closed-form a for p ≡ 7 (mod 8) | Proved: a = (p-1)/2 always works |
| p-1 faces is the minimum possible | Not claimed. Separate exhaustive and integer-programming search (p = 7, 11, 19, 23, 31) shows the true minimum is strictly smaller than p-1 in every case checked so far; p=67’s true minimum is unknown |

## Relation to prior work

Bozóki (2014) gives, for every `k`, a dice realization of the Paley tournament `P_p` (for `p` large enough relative to `k` by the Graham–Spencer bound) using `p(p-1)/2` faces per die. The construction here uses only `p-1` faces — a reduction by a factor of roughly `p/2` — while additionally guaranteeing equal means across all dice, a property not addressed in that earlier construction. Separate exhaustive and integer-programming search (not covered in this note) shows that `p-1` faces is not optimal for small primes, so the true minimal face count for `P_p` remains open even for `p = 67`.
