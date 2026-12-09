# /// script
# requires-python = ">=3.13"
# dependencies = [
#     "numpy",
# ]
# ///
import time
import random
from collections import defaultdict
from math import factorial
from itertools import count

MOD_BASE = 10**9 + 9
LIM = 1000

def create_catalan_number_generator():
    numerator   = 1 # (2n)!
    denominator = 1 # n! * (n+1)!
    for i in count(1):
        yield (numerator // denominator) % MOD_BASE

        numerator *= 2 * i * (2 * i - 1)
        denominator *= i * (i + 1)

catalan_numbers = []
catalan_number_generator = create_catalan_number_generator()

def get_catalan(n):
    assert n >= 0

    while n >= len(catalan_numbers):
        catalan_numbers.append(next(catalan_number_generator))

    return catalan_numbers[n]

# print(get_catalan(0))
# print(get_catalan(1))
# print(get_catalan(2))
# print(get_catalan(3))
# exit()

# def compute_gamma_cleaned(k, verbose=0):

def increment(kappa, index, kc, checked=True):
    while index >= len(kappa):
        kappa.append(0)
    kappa[index] += kc
    if checked:
        kappa[index] = kappa[index] % MOD_BASE

def compute_gamma(k, verbose=0):
    kappa_max = k
    kappa_sizes = defaultdict(int)
    kappa_sizes[k] = 1
    kappa = { k: {0: 1} }

    max_kappa_len = 0
    while k > 0:
        for i in range(k):
            j = k - i - 1

            kappa.setdefault(j, defaultdict(int))
            c = get_catalan(i)
            for index in range(kappa_sizes[k]):

                if index + i + 1 > kappa_max:
                    break

                if index not in kappa[k]:
                    continue

                kc = kappa[k][index] * c
                # kappa[j][index] += kc
                kappa[j][index] = (kappa[j][index] + kc) % MOD_BASE
                # kappa[j][index + i + 1] -= kc
                kappa[j][index + i + 1] = (kappa[j][index + i + 1] - kc) % MOD_BASE
                kappa_sizes[j] = max(kappa_sizes[j], index + i + 2)

        del kappa[k]

        k -= 1

    epsilon = kappa[0]
    for i in range(len(epsilon) - 1, 2 - 1, -1):
        epsilon[i - 2] += epsilon[i]
        epsilon[i - 1] += epsilon[i]
        epsilon[i] = 0

    return epsilon[1] % MOD_BASE

if __name__ == "__main__":
    assert compute_gamma(100, verbose=0) == 71792794
    seen_gammas = set()
    for i in range(1, 1001):
        gamma = compute_gamma(i, verbose=0)
        print(i, gamma)
        assert gamma not in seen_gammas
        seen_gammas.add(gamma)

