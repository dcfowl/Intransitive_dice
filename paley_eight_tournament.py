#!/usr/bin/env python3
"""Generate and inspect an eight-die Paley tournament.

The construction follows the supplied eight_player_dice.py. Each die has
p-1 faces. For distinct labels i,j, the net side-by-side win margin is
2*h*chi(i-j), so the sign determines the tournament edge.
"""
import argparse
import itertools
import random
import math


def is_prime(n):
    if n < 2:
        return False
    for d in range(2, math.isqrt(n) + 1):
        if n % d == 0:
            return False
    return True


def build_system():
    # First prime p == 3 (mod 4) above the supplied Graham-Spencer bound.
    p = 7**2 * 2**12 + 1
    while p % 4 != 3 or not is_prime(p):
        p += 1

    squares = sorted({x * x % p for x in range(1, p)})
    square_set = set(squares)

    def chi(value):
        value %= p
        if value == 0:
            return 0
        return 1 if value in square_set else -1

    h = -sum(t * chi(t) for t in range(p)) // p
    a, running_total = 0, 0
    while running_total != h:
        a += 1
        running_total += chi(a)

    return p, squares, chi, h, a


def die_faces(label, p, squares, a):
    """Return the actual p-1 face values for one die."""
    faces = []
    half = len(squares)
    for offset in (a, p - 1 - a):
        for row, q in enumerate(squares):
            faces.append(p * (len(faces)) + (offset + q * label) % p + 1)
    assert len(faces) == p - 1
    return faces


def find_common_winner(opponents, p, chi):
    """Find a label that beats every opponent; None if not found."""
    opponent_set = set(opponents)
    for candidate in range(p):
        if candidate not in opponent_set and all(
            chi(candidate - opponent) == 1 for opponent in opponents
        ):
            return candidate
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=20261214,
                        help="random seed for selecting eight dice")
    parser.add_argument("--players", type=int, nargs=8,
                        help="use these eight distinct die labels instead of random selection")
    parser.add_argument("--verify-faces", action="store_true",
                        help="construct all eight dice and compare every face position")
    args = parser.parse_args()

    p, squares, chi, h, a = build_system()
    if args.players:
        players = args.players
        if len(set(players)) != 8 or any(x < 0 or x >= p for x in players):
            parser.error("players must be eight distinct labels in range 0..p-1")
    else:
        players = sorted(random.Random(args.seed).sample(range(p), 8))

    # Matrix entry +1 means row player beats column player; -1 means loses.
    matrix = [[0] * 8 for _ in range(8)]
    wins = [0] * 8
    margins = {}
    for i in range(8):
        for j in range(i + 1, 8):
            net = 2 * h * chi(players[i] - players[j])
            matrix[i][j] = 1 if net > 0 else -1
            matrix[j][i] = -matrix[i][j]
            margins[(i, j)] = net
            if net > 0:
                wins[i] += 1
            else:
                wins[j] += 1

    print(f"p={p:,}; faces per die={p-1:,}; h={h}; offsets=({a}, {p-1-a})")
    print("Player labels:", players)
    print("\nMatchup matrix (+1=row beats column, -1=row loses):")
    print("       " + " ".join(f"{i:>7}" for i in range(8)))
    for i, label in enumerate(players):
        print(f"{label:>7} " + " ".join(f"{v:>7}" for v in matrix[i]))
    print("\nWin totals:")
    for label, count in sorted(zip(players, wins), key=lambda item: (-item[1], item[0])):
        print(f"  die {label}: {count} wins, {7-count} losses")

    cycles = []
    for i, j, k in itertools.combinations(range(8), 3):
        if matrix[i][j] == matrix[j][k] == matrix[k][i] == 1:
            cycles.append((players[i], players[j], players[k]))
        elif matrix[i][k] == matrix[k][j] == matrix[j][i] == 1:
            cycles.append((players[i], players[k], players[j]))
    print(f"\nDirected 3-cycles: {len(cycles)} of 56 triples")
    for cycle in cycles:
        print("  " + " -> ".join(map(str, cycle)) + " -> " + str(cycle[0]))

    print("\nCommon-winner check for each seven-player subset:")
    for omitted in range(8):
        opponents = [x for i, x in enumerate(players) if i != omitted]
        winner = find_common_winner(opponents, p, chi)
        print(f"  omit {players[omitted]}: common winner = {winner}")

    all_eight_winner = find_common_winner(players, p, chi)
    print(f"\nA die beating all eight selected dice: {all_eight_winner}")

    if args.verify_faces:
        print("\nVerifying actual face lists (this is slower)...")
        dice = {label: die_faces(label, p, squares, a) for label in players}
        for i in range(8):
            for j in range(i + 1, 8):
                left, right = dice[players[i]], dice[players[j]]
                net = sum((x > y) - (x < y) for x, y in zip(left, right))
                expected = 2 * h * chi(players[i] - players[j])
                assert net == expected, (players[i], players[j], net, expected)
        print("PASS: all 28 actual die-vs-die comparisons match the Paley formula.")


if __name__ == "__main__":
    main()
