import random

def is_prime(n):
    return n > 1 and all(n % d for d in range(2, int(n**0.5) + 1))

# First prime of the form 4m + 3 above the Graham-Spencer bound for k = 7
p = 7**2 * 2**12 + 1
while not (p % 4 == 3 and is_prime(p)):
    p += 1

squares = sorted({x * x % p for x in range(1, p)})
is_square = set(squares)
chi = lambda m: 0 if m % p == 0 else (1 if m % p in is_square else -1)

h = -sum(t * chi(t) for t in range(p)) // p
a, total = 0, 0
while total != h:
    a += 1
    total += chi(a)

def die(j):
    """The p - 1 face values of die j (too many dice to store them all)."""
    rows = [(s, q) for s in (a, p - 1 - a) for q in squares]
    return [p * r + (s + q * j) % p + 1 for r, (s, q) in enumerate(rows)]

print(f"p = {p}, h = {h}, a = {a}, second offset = {p - 1 - a}")

# Spot checks: compare real faces (different sides cancel, so compare side by side)
for _ in range(20):
    i, j = random.sample(range(p), 2)
    net = sum(1 if x > y else -1 for x, y in zip(die(i), die(j)))
    assert net == 2 * h * chi(i - j)
print("20 random matchups follow the Paley pattern")

opponents = random.sample(range(p), 7)
winner = next(d for d in range(p) if all(chi(d - x) == 1 for x in opponents))
print(f"example: die {winner} beats all of {opponents}")
