import math
import numpy as np

m1 = 211067362    #matricula de Robson Lima de Oliveira
m2 = 231025735    #matricula de Diego Israel Aragao de Matos

m = (m1 + m2) % 100

k = 4 + (m % 5)
r = 0.55 + 0.02*((math.floor(m/5)) % 10)

pi = [((r**(i))*(1-r))/(1-r**(k)) for i in range(0,k-1)]

H = -sum(p * math.log2(p) for p in pi)

A = np.arange(k, dtype=np.uint8)

dados = np.random.choice(A,5000000,pi)

dados.tofile("fonte_sintetica_dr.bin")

