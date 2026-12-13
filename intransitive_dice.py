from itertools import combinations

# The spreadsheet exactly as typed (columns A to S are the 19 dice)
TABLE = [
    [ 6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,  1,  2,  3,  4,  5],
    [ 6,  4,  2, 19, 17, 15, 13, 11,  9,  7,  5,  3,  1, 18, 16, 14, 12, 10,  8],
    [ 6,  3, 19, 16, 13, 10,  7,  4,  1, 17, 14, 11,  8,  5,  2, 18, 15, 12,  9],
    [ 6, 10, 14, 18,  3,  7, 11, 15, 19,  4,  8, 12, 16,  1,  5,  9, 13, 17,  2],
    [ 6, 11, 16,  2,  7, 12, 17,  3,  8, 13, 18,  4,  9, 14, 19,  5, 10, 15,  1],
    [ 6, 12, 18,  5, 11, 17,  4, 10, 16,  3,  9, 15,  2,  8, 14,  1,  7, 13, 19],
    [ 6, 13,  1,  8, 15,  3, 10, 17,  5, 12, 19,  7, 14,  2,  9, 16,  4, 11, 18],
    [ 6, 17,  9,  1, 12,  4, 15,  7, 18, 10,  2, 13,  5, 16,  8, 19, 11,  3, 14],
    [ 6, 15,  5, 14,  4, 13,  3, 12,  2, 11,  1, 10, 19,  9, 18,  8, 17,  7, 16],
    [14, 15, 16, 17, 18, 19,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13],
    [14, 12, 10,  8,  6,  4,  2, 19, 17, 15, 13, 11,  9,  7,  5,  3,  1, 18, 16],
    [14, 11,  8,  5,  2, 18, 15, 12,  9,  6,  3, 19, 16, 13, 10,  7,  4,  1, 17],
    [14, 18,  3,  7, 11, 15, 19,  4,  8, 12, 16,  1,  5,  9, 13, 17,  2,  6, 10],
    [14, 19,  5, 10, 15,  1,  6, 11, 16,  2,  7, 12, 17,  3,  8, 13, 18,  4,  9],
    [14,  1,  7, 13, 19,  6, 12, 18,  5, 11, 17,  4, 10, 16,  3,  9, 15,  2,  8],
    [14,  2,  9, 16,  4, 11, 18,  6, 13,  1,  8, 15,  3, 10, 17,  5, 12, 19,  7],
    [14,  6, 17,  9,  1, 12,  4, 15,  7, 18, 10,  2, 13,  5, 16,  8, 19, 11,  3],
    [14,  4, 13,  3, 12,  2, 11,  1, 10, 19,  9, 18,  8, 17,  7, 16,  6, 15,  5]
]

# Face value = 19 * row + cell, with rows counted from 0
dice = [[19 * r + v for r, v in enumerate(col)] for col in zip(*TABLE)]

def beats(a, b):
    """True if die a wins more than half of all rolls against die b."""
    return 2 * sum(x > y for x in a for y in b) > len(a) * len(b)

assert sorted(f for d in dice for f in d) == list(range(1, 343))

triples = list(combinations(range(19), 3))
failed = [t for t in triples
          if not any(all(beats(d, dice[i]) for i in t) for d in dice)]

print(f"Checked {len(triples)} sets of 3 opponents: {len(failed)} failures")
print("Solves the 4-player problem" if not failed else "Not a solution")
