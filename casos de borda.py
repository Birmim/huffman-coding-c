import random 
#caso de borada a)
with open("vazio.bin", "wb") as f:
    pass

#caso de borada b)
with open("unico_byte.bin", "wb") as f:
    f.write(b"R")

#caso de borda c)
with open("unico_byte_repetido.bin", "wb") as f:
    f.write(b"R"  * 1000000)

#caso de borda d)

data = list(range(256))
data.extend(random.randint(0, 255) for i in range(50))


with open("quase_uniforme.bin", "wb") as f:
    f.write(bytes(data))
