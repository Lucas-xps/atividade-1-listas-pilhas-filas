# Lucas reis de oliveira (202111140034)

# QUESTÃO 1 - PALÍNDROMO COM PILHA

class Pilha:
    def __init__(self):
        self.itens = []           # lista usada como pilha (topo = fim da lista)

    def inserir(self, c):         # empilha um caractere
        self.itens.append(c)

    def remover(self):            # desempilha e retorna o topo
        return self.itens.pop() if self.itens else None

    def topo(self):               # consulta o topo sem remover
        return self.itens[-1] if self.itens else None

    def vazia(self):
        return len(self.itens) == 0


def eh_palindromo(cadeia):
    # Empilha todos os caracteres; ao desempilhar eles saem invertidos.
    # Se a cadeia invertida for igual à original, é palíndromo.
    pilha = Pilha()
    for c in cadeia:
        pilha.inserir(c)

    for c in cadeia:
        if pilha.remover() != c:
            return False
    return True               # vazia ou de tamanho 1 também retorna True


# QUESTÃO 2 - DANCETERIA COM FILA 

class Fila:
    def __init__(self):
        self.itens = []

    def enfileirar(self, x):
        self.itens.append(x)

    def desenfileirar(self):
        return self.itens.pop(0) if self.itens else None

    def vazia(self):
        return len(self.itens) == 0


def danceteria(chegadas):
    # chegadas: lista de tuplas ("H" ou "M", nome), na ordem de chegada.
    # Cada fila guarda quem está esperando um par (os "sobressalentes").
    homens, mulheres = Fila(), Fila()
    pares = []

    for sexo, nome in chegadas:
        if sexo == "H":
            if not mulheres.vazia():                  # tem mulher esperando: forma par
                pares.append((nome, mulheres.desenfileirar()))
            else:
                homens.enfileirar(nome)               # senão, espera na fila
        else:
            if not homens.vazia():
                pares.append((homens.desenfileirar(), nome))
            else:
                mulheres.enfileirar(nome)

    return pares, homens.itens, mulheres.itens


# TESTES 

if __name__ == "__main__":
    print("--- Questão 1 ---")
    for s in ["ovo", "ana", "1001", "a", " ", "", "casa"]:
        print(repr(s), "->", eh_palindromo(s))

    print("\n--- Questão 2 ---")
    chegadas = [("H", "João"), ("H", "Pedro"), ("M", "Maria"), ("H", "Lucas"),
                ("M", "Ana"), ("M", "Bia"), ("M", "Carla")]
    pares, sobra_h, sobra_m = danceteria(chegadas)
    for h, m in pares:
        print("Par:", h, "e", m)
    print("Homens sobrando:", sobra_h)
    print("Mulheres sobrando:", sobra_m)
