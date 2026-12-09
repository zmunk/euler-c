
SIZE = 5000

catalan = [1]
arabi = [-1]

for i in range(1, SIZE):
    catalan.append(0)
    for j in range(i):
        catalan[i] += catalan[j] * catalan[i - 1 - j]

    arabi.append(0)
    for j in range(i):
        arabi[i] -= arabi[j] * catalan[i - 1 - j]

    # print(f"{catalan[i] = }")
    # print(f"{arabi[i] = }")

    if (arabi[i - 1] > 0):
        print(f"{arabi[i] / arabi[i - 1] = }")
