cartao_str = input("Número: ")
try:
    cartao = int(cartao_str)
except ValueError:
    print("INVALID")
    
aux1 = cartao
cont = 0
somatorio = 0
fim = 0
primeiro = 0
segundo = 0

while aux1 != 0:
    aux2 = aux1 % 10
    aux1 //= 10
    if cont % 2 != 0:
        aux2 *= 2
        if aux2 > 9:
            somatorio += aux2 % 10
            somatorio += 1
        else:
            somatorio += aux2
    else:
        somatorio += aux2
    segundo = primeiro % 10
    primeiro = fim
    fim = aux1
    cont += 1

if somatorio % 10 == 0:
    if ((primeiro == 3 and (segundo == 4 or segundo == 7)) and cont == 15):
        print("AMEX")
    elif (primeiro == 5 and (1 <= segundo <= 5) and cont == 16):
        print("MASTERCARD")
    elif (primeiro == 4 and (13 <= cont <= 16)):
        print("VISA")
    else:
        print("INVALID")
else:
    print("INVALID")
