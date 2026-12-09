import math

class Vector:
    def __init__(self, vec):
        self._vec = vec

    def __mul__(self, other):
        if isinstance(other, int):
            return Vector([x * other for x in self._vec])
        else:
            raise NotImplementedError()

    def __add__(self, other):
        if isinstance(other, Vector):
            assert(len(self._vec) == len(other._vec))
            return Vector([x + y for x, y in zip(self._vec, other._vec)])
        else:
            raise NotImplementedError(f"<Vector> + <{type(other).__name__}>")

    def __str__(self):
        return str(self._vec)

    def __repr__(self):
        return repr(self._vec)

class Matrix:
    def __init__(self, mat):
        self._mat = mat

    def __mul__(self, other):
        if isinstance(other, int):
            res = []
            for row in self._mat:
                res.append([x * other for x in row])
            return Matrix(res)
        elif isinstance(other, Vector):
            vec = other._vec
            res = []
            for row in self._mat:
                assert(len(row) == len(vec))
                res.append(math.sumprod(row, vec))
            return Vector(res)
        elif isinstance(other, Matrix):
            res = []
            for row_index in range(len(self._mat)):
                res.append([])
                for col_index in range(len(other._mat[0])):
                    res[-1].append(0)
                    for i in range(len(self._mat[0])):
                        res[-1][-1] += self._mat[row_index][i] * other._mat[i][col_index]
            return Matrix(res)
        raise NotImplementedError(f"<Matrix> * <{type(other).__name__}>")

    def __add__(self, other):
        if isinstance(other, Matrix):
            res = []
            for self_row, other_row in zip(self._mat, other._mat):
                res.append([x + y for x, y in zip(self_row, other_row)])
            return Matrix(res)
        else:
            raise NotImplementedError(f"<Matrix> * <{type(other).__name__}>")

    def __sub__(self, other):
        if isinstance(other, Matrix):
            res = []
            for self_row, other_row in zip(self._mat, other._mat):
                res.append([x - y for x, y in zip(self_row, other_row)])
            return Matrix(res)
        else:
            raise NotImplementedError(f"<Matrix> * <{type(other).__name__}>")


    def __repr__(self):
        s = "[\n"
        for row in self._mat:
            s += "  " + str(row) + "\n"
        s += "]"
        return s

if __name__ == "__main__":
        
    T1 = Matrix([
        [ 1, -1],
        [-1,  0],
    ])

    e1 = Vector([1, 0])

    d1 = 1
    e2 = T1 * e1 * d1
    print(f"{e2 = }")

    T2 = Matrix([
        [ 0, -1 ],
        [-1, -1 ],
    ])

    d2 = d1 * d1

    e3 = T2 * e1 * d2 + T1 * e2 * d1
    print(f"{e3 = }")

    T3 = Matrix([
        [ 0, -2],
        [-2, -2],
    ])

    e4 = (T1 * T2 * 2 + T3 * 2 + T1 * T1 * T1) * e1 * d1**3
    print(f"{e4 = }")
