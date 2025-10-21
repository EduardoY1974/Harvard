
while True:
    try:
        n_str = input("Troca devida: ")
        n = float(n_str)
        centavos = round(n * 100)
        if centavos >= 1 and centavos <= 340000013025280:
            break
        else:
            print("O valor deve ser maior que 0.")
    except ValueError:
        print("Por favor, digite um número.")

cont_moedas = 0
while centavos != 0:
    if centavos >= 25:
        centavos -= 25
        cont_moedas += 1
    elif centavos >= 10:
        centavos -= 10
        cont_moedas += 1
    elif centavos >= 5:
        centavos -= 5
        cont_moedas += 1
    else:
        centavos -= 1
        cont_moedas += 1

print(cont_moedas)
