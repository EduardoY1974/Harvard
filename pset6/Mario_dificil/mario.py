while True:
    try:
        n = int(input("Tamanho: "))
        if 1 <= n <= 8:
            break
    except ValueError:
        print("Por favor, digite um número inteiro.")
    print("O tamanho deve ser entre 1 e 8.")

for i in range(n):
    # Primeira pirâmide (alinhada à direita)
    for x in range(1, n + 1):
        if x >= (n - i):
            print("#", end="")
        else:
            print(" ", end="")

        # Espaço entre as pirâmides
    print("  ", end="")

    # Segunda pirâmide (alinhada à esquerda)
    for x in range(i + 1):
        print("#", end="")

    print()
