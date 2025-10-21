import re
import math


texto = input("Text: ")
frases = 0
palavras = 1  # Inicializamos com 1 porque a última palavra não termina com espaço
letras = 0

for char in texto:
    if char.isalpha():
        letras += 1
    elif char == ' ':
        palavras += 1
    elif char in ['.', '!', '?']:
        frases += 1

L = (letras / palavras) * 100
S = (frases / palavras) * 100
indice = 0.0588 * L - 0.296 * S - 15.8
valor_inteiro = round(indice)

if valor_inteiro >= 16:
    print("Grade 16+")
elif valor_inteiro < 1:
    print("Before Grade 1")
else:
    print(f"Grade {valor_inteiro}")
