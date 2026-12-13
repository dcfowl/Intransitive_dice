from itertools import combinations

p = 331
squares = sorted({x * x % p for x in range(1, p)})
chi = lambda m: 0 if m % p == 0 else (1 if m % p in squares else -1)

h = -sum(t * chi(t) for t in range(p)) // p
a, total = 0, 0
while total != h:            # first a whose running total equals h
    a += 1
    total += chi(a)

table = [[(s + q * c) % p + 1 for c in range(p)]
         for s in (a, p - 1 - a) for q in squares]
columns = list(zip(*table))

# Net wins of die i over die j (different rows cancel out)
def net(i, j):
    return sum((x > y) - (x < y) for x, y in zip(columns[i], columns[j]))

beats = [[net(i, j) > 0 for j in range(p)] for i in range(p)]
assert all(beats[i][j] == (chi(i - j) == 1) for i in range(p) for j in range(p))

# The maps x -> square*x + shift preserve "beats" and send any winning pair
# to (0, 1), so only groups of 5 containing dice 0 and 1 need checking.
beaten_by = [sum(1 << i for i in range(p) if beats[i][j]) for j in range(p)]
first = beaten_by[0] & beaten_by[1]
checked = failed = 0
for x, y, z in combinations(range(2, p), 3):
    checked += 1
    failed += first & beaten_by[x] & beaten_by[y] & beaten_by[z] == 0

print(f"h = {h}, a = {a}")
print(f"{p} dice, {len(table)} faces: checked {checked} groups, {failed} failures")
