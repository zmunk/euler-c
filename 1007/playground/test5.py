# /// script
# requires-python = ">=3.13"
# dependencies = [
#     "numpy",
# ]
# ///
import numpy as np
from itertools import count
from math import factorial
from test4 import get_groupings, compute_counts, FibonacciTerm

# catalan = [1, 2, 5, 14, 42, 132, 429, 1430, 4862]
# a = [1, 2, 5, 14, 42, 132, 429, 1430, 4862]

catalan = []
for i in range(1, 20):
    catalan.append(factorial(2 * i) // (factorial(i) * factorial(i + 1)))
print(f"{len(catalan)} catalan numbers generated")
# exit()
# def generate_catalan():
# (2n)! / ( n! * (n + 1)! )

def printf(v):
    print(format(v, "10d"), end="")

def compute(vals, coeffs):
    assert len(vals) == len(coeffs)
    acc = 0
    for i, (v, c) in enumerate(zip(vals, coeffs)):
        if i % 2 == 0:
            acc -= v * c
        else:
            acc += v * c
    return acc


def solve_col(col, n):
    # e.g. col = [-2, -2, -2, ...], n = 3
    # e.g. col = [-6, -8, -17, -46,...], n = 4

    assert catalan[0] == 1
    assert catalan[1] == 2

    A = np.zeros((n, n))
    b = np.zeros(n)
    for i in range(n):
        A[i] = [c * (-1)**(j+1) for j, c in enumerate(catalan[i:n+i])]
        b[i] = col[i] + catalan[n+i] * (-1)**n

    result = [int(round(val)) for val in np.linalg.solve(A, b)]
    return result

assert solve_col([-2, -2, -2], 3) == [10, 12, 6]
assert solve_col([-6, -8, -17, -46], 4) == [28, 36, 24, 8]

def get_col(col_num, num_terms):
    res = []
    for j in count(2):
        groupings = get_groupings(tuple([FibonacciTerm(i) for i in range(j)]))
        total_counts = None
        for g in groupings:
            counts = compute_counts(g)
            if total_counts is None:
                total_counts = counts
            else:
                total_counts = [a + b for a,b in zip(total_counts, counts)]
        if len(total_counts) > col_num:
            res.append(total_counts[col_num])
            if len(res) == num_terms:
                return res

if __name__ == "__main__":
    print([1])
    for i in range(2, 8):
        col = solve_col(get_col(i, i - 1), i - 1) + [1]
        print(col[::-1])
    # i = 5
    # print()
    # i += 1
    # print(solve_col(get_col(i, i - 1), i - 1) + [1])
    exit()
    solve_col([-2, -2, -2], 3)
    exit()

    A = np.array([
        [14,    -5,  2,  -1], # -6 + 42
        [42,   -14,  5,  -2], # -8 + 132
        [132,  -42, 14,  -5], # -17 + 429
        [429, -132, 42, -14], # -46 + 1430
    ])
    b = np.array([
        -6 + 42,
        -8 + 132,
        -17 + 429,
        -46 + 1430,
    ])

    x = np.linalg.solve(A, b)
    # print(x)  # [ 6. 12. 10.]

    # exit()
    for i in range(10):
        assert i < len(a), "not enough values defined in a"
        printf(a[i])
        printf(compute(a[i:i+1], (1,)))
        if i > 0:
            printf(compute(a[i-1:i+1], (2, 1)))
        if i > 1:
            printf(compute(a[i-2:i+1], (4, 4, 1)))
        if i > 2:
            printf(compute(a[i-3:i+1], (10, 12, 6, 1)))
        if i > 3:
            printf(compute(a[i-4:i+1], (28, 36, 24, 8, 1)))
        print()



