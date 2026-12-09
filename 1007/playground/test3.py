from itertools import count
from functools import cache
from test2 import MOD_BASE, I, Matrix

@cache
def fib(n):
    assert n >= 0
    if n == 0:
        return 0
    if n == 1:
        return 1
    return (fib(n - 1) + fib(n - 2)) % MOD_BASE

@cache
def get_d(n):
    assert n > 0
    if n == 1:
        return 1

    d_values = [get_d(k) for k in range(1, n)]
    acc = 0
    for k in range(0, n - 1):
        acc += d_values[k] * d_values[n - 2 - k]

    return acc % MOD_BASE

def get_u_matrix(n):
    f_n_minus_one = fib(n - 1) % MOD_BASE
    f_n = fib(n) % MOD_BASE
    f_n_plus_one = fib(n + 1) % MOD_BASE

    m = (I - Matrix([
        [f_n_minus_one, f_n],
        [f_n, f_n_plus_one],
    ])) * get_d(n)

    checked_mat = []
    for row in m._mat:
        checked_mat.append([x % MOD_BASE for x in row])

    return Matrix(checked_mat)


if __name__ == "__main__":

    seen = set()

    # for i in range(1, 10000):
    # while True:
    for i in count(1):
        u = get_u_matrix(i)
        print(f"U{i} = {u}")

        key = (u._mat[0][0], u._mat[0][1], u._mat[1][0], u._mat[1][1])
        assert key not in seen
        seen.add(key)
