#Programacion y metodos numericos 1S-2023
#Profesora Dra. Patricia Arévalo
#Saulo Bernal Moreira

from subprocess import call
from math import sqrt
import random

call(["cc", "-lm", "leapfrog.c", "-o", "leapfrog"])

masas = [0.5, 2, 8]

for m in masas:
	for i in range(10):
		rx = ((-1)**random.randint(1,2)) * random.uniform(2, 15)
		ry = ((-1)**random.randint(1,2)) * random.uniform(2, 15)
		r2 = rx**2 + ry**2

		v_abs = random.uniform(0, 5)
		v = [-v_abs * rx/sqrt(r2), -v_abs * ry/sqrt(r2)]

		try:
			call(["./leapfrog", "40", "0.01", str(rx), str(ry), "0", str(v[0]), str(v[1]), "0", str(m)])
		except:
			print("Error de compilacion, porfavor compile el algoritmo en un terminal.\n")
			exit()