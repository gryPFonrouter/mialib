"""
mialib.benchmark - prove di velocita' (controparte Python di benchmark.h).
Ogni funzione stampa il tempo e lo restituisce in secondi.
"""
import math
import time

__all__ = ["benchmark_matrix", "benchmark_math"]


def benchmark_matrix(n=1200):
    """moltiplicazione di due matrici n x n (liste di liste, ordine i-k-j). n: lato (originale 1200)"""
    a = [[1.001 for _ in range(n)] for _ in range(n)]
    b = [[0.999 for _ in range(n)] for _ in range(n)]
    c = [[0.0 for _ in range(n)] for _ in range(n)]
    start = time.time()
    for i in range(n):
        for k in range(n):
            r = a[i][k]
            b_k = b[k]
            c_i = c[i]
            for j in range(n):
                c_i[j] += r * b_k[j]
    end = time.time()
    print(f"[Python] Matrix Mult ({n}x{n}): {end - start:.4f} secondi")
    return end - start


def benchmark_math(n=10000000):
    """ciclo di n iterazioni di sin(i)*cos(i)+sqrt(i). n: iterazioni (originale 10 milioni)"""
    start = time.time()
    val = 0.0
    _sin = math.sin
    _cos = math.cos
    _sqrt = math.sqrt
    for i in range(n):
        val += _sin(i) * _cos(i) + _sqrt(i)
    end = time.time()
    print(f"[Python] Math Loop ({n} iterazioni): {end - start:.4f} secondi (val: {val:.2f})")
    return end - start
