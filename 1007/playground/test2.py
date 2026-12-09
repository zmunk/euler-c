from functools import cache
from test1 import Matrix, Vector

@cache
def get_d(n):
    assert n > 0
    if n == 1:
        return 1

    d_values = [get_d(k) for k in range(1, n)]
    acc = 0
    for k in range(0, n - 1):
        acc += d_values[k] * d_values[n - 2 - k]
    return acc

@cache
def fib(n):
    assert n >= 0
    if n == 0:
        return 0
    if n == 1:
        return 1
    return fib(n - 1) + fib(n - 2)

I = Matrix([
    [1, 0],
    [0, 1],
])

def get_u_matrix(n):
    f_n_minus_one = fib(n - 1)
    f_n = fib(n)
    f_n_plus_one = fib(n + 1)

    return (I - Matrix([
        [f_n_minus_one, f_n],
        [f_n, f_n_plus_one],
    ])) * get_d(n)

MOD_BASE = 10**9 + 9

def example():
    u1 = get_u_matrix(1)
    u2 = get_u_matrix(2)
    u3 = get_u_matrix(3)
    u4 = get_u_matrix(4)

    w0 = I
    w1 = u1
    w2 = u2 + u1 * w1

    w3 = u1 * w2 + u2 * w1 + u3 * w0
    print(f"{w3 = }")

    w4 = u1 * w3 + u2 * w2 + u3 * w1 + u4 * w0
    print(f"{w4 = }")

    # w3 = u3 + u2 * w2 + u1 * w1
    # w4 = u4 + u3 * w3 + u2 * w2 + u1 * u1

    # print(w4)


if __name__ == "__main__":
    example()
    exit()
    # U1 = get_u_matrix(1)
    # U2 = get_u_matrix(2)
    # U3 = get_u_matrix(3)

    n = 10**7 + 1
    # n = 100 + 1
    # n = 10 + 1

    u_matrices = [None]

    for i in range(1, n):
        u_matrices.append(get_u_matrix(i))

        if len(u_matrices) % 1000 == 0:
            print(f"[INFO] generated {len(u_matrices)} U matrices")

    print("[INFO] generated all U matrices")

    e = []
    for i in range(1, n):
        e.append(u_matrices[i])

    # i = 0

    for i in range(n - 2):
        for j in range(1, n - 1 - i):
            e[i + j] += e[i] * u_matrices[j]
        e[i] = None

    print(f"{e[-1] = }")
    print(f"{e[-1] * Vector([1, 0]) = }")
    print(f"Output: {(e[-1] * Vector([1, 0]))._vec[1]}")

    out = (e[-1] * Vector([1, 0]))._vec[1]
    print(f"Output mod 10⁹ + 9: {out % MOD_BASE}")


    # print(f"{U1 = }")
    # print(f"{U2 = }")
    # print(f"{U3 = }")
