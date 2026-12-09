from functools import cache

@cache
def get_fibonacci(n):
    if n == 0:
        return 0
    if n == 1:
        return 1
    assert n > 1
    return get_fibonacci(n - 1) + get_fibonacci(n - 2)

assert get_fibonacci(0) == 0
assert get_fibonacci(1) == 1
assert get_fibonacci(2) == 1
assert get_fibonacci(3) == 2
assert get_fibonacci(4) == 3
assert get_fibonacci(5) == 5
assert get_fibonacci(6) == 8

@cache
def get_groupings(terms) -> tuple:
    assert len(terms) > 0
    if len(terms) == 1:
        groupings = [ terms[0] ]
    else:
        groupings = []
        for i in range(len(terms) - 1, 0, -1):
            for a in get_groupings(terms[:i]):
                for b in get_groupings(terms[i:]):
                    groupings.append((a, b))
    return tuple(groupings)

def format_group(g) -> str:
    if isinstance(g, FibonacciTerm):
        return str(g)
    elif isinstance(g, list):
        assert len(g) == 2
        return f"({format_group(g[0])} - {format_group(g[1])})"
    else:
        raise NotImplementedError(f"group: {g}")

class FibonacciTerm:
    def __init__(self, num):
        self._num = num

    def __str__(self):
        return f"f{self._num}"

    def __repr__(self):
        return str(self)

    def value(self):
        return get_fibonacci(self._num)

def inverted(g):
    return [-a for a in g]

def compute_counts(g: tuple | FibonacciTerm) -> list:
# def compute_counts(g: list | FibonacciTerm) -> list:
    if isinstance(g, FibonacciTerm):
        return [1]
    if isinstance(g, tuple):
        assert len(g) == 2
        return compute_counts(g[0]) + inverted(compute_counts(g[1]))
    raise NotImplementedError(f"{type(g) = }")

def print_groupings(groupings):
    for g in groupings:
        print(format_group(g), "=", evaluate_grouping(g))
        print(compute_counts(g))

def evaluate_grouping(g: list | FibonacciTerm):
    if isinstance(g, FibonacciTerm):
        return g.value()
    if isinstance(g, list):
        assert len(g) == 2
        return evaluate_grouping(g[0]) - evaluate_grouping(g[1])

    raise NotImplementedError(f"group: {g}")

# print_groupings(get_groupings([FibonacciTerm(i) for i in range(5)]))
if __name__ == "__main__":
    for j in range(2, 20):
        groupings = get_groupings(tuple([FibonacciTerm(i) for i in range(j)]))
        # print_groupings(groupings)

        total_counts = None
        for g in groupings:
            # print(f"{g = }")
            counts = compute_counts(g)
            # print(f"{counts = }")
            if total_counts is None:
                total_counts = counts
            else:
                total_counts = [a + b for a,b in zip(total_counts, counts)]
        # print(f"{total_counts = }")
        for c in total_counts:
            print(format(c, "20d"), end="")
        print()


        acc = 0
        for i, c in enumerate(total_counts):
            acc += get_fibonacci(i) * c
        # print(f"{acc = }")
        # print()



    # print(groupings[0])
    # print(compute_counts(groupings[0]))





             #       1                  -1
             #       2                  -2                   0
             #       5                  -5                   1                  -1
             #      14                 -14                   4                  -2                  -2
             #      42                 -42                  14                  -6                  -2                  -6
             #     132                -132                  48                 -20                  -2                  -8                 -18
             #     429                -429                 165                 -69                   1                 -17                 -23                 -57
             #    1430               -1430                 572                -242                  20                 -46                 -44                 -74                -186
             #    4862               -4862                2002                -858                 110                -142                -102                -146                -242                -622
             #   16796              -16796                7072               -3068                 494                -472                -262                -356                -476                -812               -2120
             #   58786              -58786               25194              -11050                2054               -1638                -714                -982               -1150               -1602               -2774               -7338
             #  208012             -208012               90440              -40052                8228               -5836               -2016               -2932               -3124               -3884               -5480               -9620              -25724
             #  742900             -742900              326876             -145996               32300              -21148               -5812               -9244               -9136              -10600              -13292              -19028              -33776              -91144
             # 2674440            -2674440             1188640             -534888              125324              -77520              -16932              -30312              -28086              -31188              -36266              -46192              -66874             -119828             -325878
             # 9694845            -9694845             4345965            -1968685              482885             -286501              -49419             -102357              -89487              -96609             -106607             -126113             -162439             -237449             -428903            -1174281
