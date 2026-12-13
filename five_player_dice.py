from itertools import combinations

def build(p, offsets):
    """Table with a row per (offset, square mod p) and a column per die."""
    squares = sorted({x * x % p for x in range(1, p)})
    return [[(a + q * c) % p + 1 for c in range(p)]
            for a in offsets for q in squares]

def check(table, players):
    """Return (opponent groups that no die beats, winning roll counts)."""
    p = len(table[0])
    dice = [[p * r + v for r, v in enumerate(col)] for col in zip(*table)]
    wins = [[sum(x > y for x in a for y in b) for b in dice] for a in dice]
    half = len(table) ** 2 / 2
    # beaten_by[j] has bit i set if die i beats die j
    beaten_by = [sum(1 << i for i in range(p) if wins[i][j] > half) for j in range(p)]
    failed = 0
    for group in combinations(range(p), players - 1):
        mask = -1
        for j in group:
            mask &= beaten_by[j]
        failed += mask == 0
    return failed, {w for row in wins for w in row if w > half}

for p, players in [(19, 4), (67, 5)]:
    failed, counts = check(build(p, (1, p - 2)), players)
    print(f"{p} dice, {p - 1} faces, {players} players: "
          f"{failed} failures, winning counts {counts} of {(p - 1) ** 2}")
