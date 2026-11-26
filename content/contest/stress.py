"""
 * Author: Team
 * Description: Edit gen per problem. Example input: n and an array.
 * Use small valid cases and an independent brute force. Try boundary sizes,
 * duplicates, repeated operations, single/full ranges; for trees, chains and stars.
 * Usage: python3 stress.py "./sol" "./brute"
"""
import random, shlex, subprocess, sys
from pathlib import Path

sol, brute = map(shlex.split, sys.argv[1:3])
r = random.Random(0)

def gen(seed):
    r.seed(seed)
    n = r.choice([1, 2, 20, r.randint(1, 20)])
    a = [r.randint(-10, 10) for _ in range(n)]
    a = [a, sorted(a), sorted(a, reverse=True), [a[0]] * n,
         [r.choice([-1, 0, 1]) for _ in a],
         ([-10, 10] * n)[:n]][seed % 6]
    return f"{n}\n" + " ".join(map(str, a)) + "\n"

for seed in range(10000):
    data = gen(seed).encode()
    Path("fail.in").write_bytes(data)
    print(seed, flush=True)
    p = subprocess.run(sol, input=data, stdout=subprocess.PIPE)
    q = subprocess.run(brute, input=data, stdout=subprocess.PIPE)
    if p.returncode or q.returncode or p.stdout.split() != q.stdout.split():
        Path("fail.out").write_bytes(p.stdout)
        Path("fail.ans").write_bytes(q.stdout)
        print("FAIL", seed, "exit", p.returncode, q.returncode)
        sys.exit(1)
print("All tests passed")
