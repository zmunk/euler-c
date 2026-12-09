from test6 import MOD_BASE, get_catalan

n = 1

def reduce_epsilon(epsilon):
# epsilon = [1, -1]
    for i in range(len(epsilon) - 1, 2 - 1, -1):
        epsilon[i - 2] += epsilon[i]
        epsilon[i - 1] += epsilon[i]
        epsilon[i] = 0


gammas = {}
gammas[1] = reduce_epsilon([1, -1])

# - 
    # print(epsilon[1] % MOD_BASE)
