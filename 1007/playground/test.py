vals = [0] * 5

for line in [
    "+----",
    "+-+--",
    "+--+-",
    "+-++-",
    "+-+--",
    "+---+",
    "+-+-+",
    "+--++",
    "+--+-",
    "+-+++",
    "+--++",
    "+-+-+",
    "+---+",
    "+--++",
]:
    for i, c in enumerate(line):
        if c == "+":
            vals[i] += 1
        elif c == "-":
            vals[i] -= 1
        else:
            raise ValueError()
print(vals)
