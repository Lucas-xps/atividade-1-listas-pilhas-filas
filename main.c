# Lucas reis de oliveira (202111140034)

QUESTAO 01



    
#include <stdio.h>
#include <string.h>

#define MAX 100

// Estrutura da Pilha
typedef struct {
    char itens[MAX];
    int topo;
} Pilha;

// Inicializa a pilha
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verifica se a pilha esta vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Insere um caractere na pilha
void inserir(Pilha *p, char c) {
    if (p->topo < MAX - 1) {
        p->itens[++p->topo] = c;
    }
}

// Remove e retorna o caractere do topo
char remover(Pilha *p) {
    if (!pilhaVazia(p)) {
        return p->itens[p->topo--];
    }
    return '\0';
}

// Consulta o elemento do topo
char consultarTopo(Pilha *p) {
    if (!pilhaVazia(p)) {
        return p->itens[p->topo];
    }
    return '\0';
}

// Verifica se a cadeia e um palindromo
int ehPalindromo(char cadeia[]) {
    Pilha p;
    inicializarPilha(&p);

    int tamanho = strlen(cadeia);

    // Insere todos os caracteres na pilha
    for (int i = 0; i < tamanho; i++) {
        inserir(&p, cadeia[i]);
    }

    // Compara a cadeia com os caracteres da pilha
    for (int i = 0; i < tamanho; i++) {
        if (consultarTopo(&p) != cadeia[i]) {
            return 0;
        }

        remover(&p);
    }

    return 1;
}

// Programa principal
int main() {
    char cadeia[MAX];

    printf("Digite uma palavra ou numero: ");
    fgets(cadeia, MAX, stdin);

    cadeia[strcspn(cadeia, "\n")] = '\0';

    if (ehPalindromo(cadeia)) {
        printf("Verdadeiro: e um palindromo.\n");
    } else {
        printf("Falso: nao e um palindromo.\n");
    }

    return 0;
}














QUESTAO 02



#include <stdio.h>
#include <string.h>

#define MAX 100
#define TAM_NOME 50

// Estrutura de uma pessoa
typedef struct {
    char sexo;
    char nome[TAM_NOME];
} Pessoa;

// Estrutura da Fila
typedef struct {
    Pessoa itens[MAX];
    int inicio;
    int fim;
    int quantidade;
} Fila;

// Inicializa a fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

// Verifica se a fila esta vazia
int filaVazia(Fila *f) {
    return f->quantidade == 0;
}

// Insere uma pessoa na fila
void enfileirar(Fila *f, Pessoa p) {
    if (f->quantidade < MAX) {
        f->itens[f->fim] = p;
        f->fim = (f->fim + 1) % MAX;
        f->quantidade++;
    }
}

// Remove a primeira pessoa da fila
Pessoa desenfileirar(Fila *f) {
    Pessoa p = {'\0', ""};

    if (!filaVazia(f)) {
        p = f->itens[f->inicio];
        f->inicio = (f->inicio + 1) % MAX;
        f->quantidade--;
    }

    return p;
}

// Organiza os pares da danceteria
void danceteria(Pessoa chegadas[], int total) {
    Fila homens, mulheres;

    inicializarFila(&homens);
    inicializarFila(&mulheres);

    printf("\n--- PARES FORMADOS ---\n");

    for (int i = 0; i < total; i++) {

        if (chegadas[i].sexo == 'H') {

            if (!filaVazia(&mulheres)) {
                Pessoa mulher = desenfileirar(&mulheres);

                printf("Par: %s e %s\n",
                       chegadas[i].nome, mulher.nome);
            } else {
                enfileirar(&homens, chegadas[i]);
            }

        } else if (chegadas[i].sexo == 'M') {

            if (!filaVazia(&homens)) {
                Pessoa homem = desenfileirar(&homens);

                printf("Par: %s e %s\n",
                       homem.nome, chegadas[i].nome);
            } else {
                enfileirar(&mulheres, chegadas[i]);
            }
        }
    }

    // Mostra os homens que sobraram
    printf("\n--- HOMENS SOBRANDO ---\n");

    while (!filaVazia(&homens)) {
        Pessoa p = desenfileirar(&homens);
        printf("%s\n", p.nome);
    }

    // Mostra as mulheres que sobraram
    printf("\n--- MULHERES SOBRANDO ---\n");

    while (!filaVazia(&mulheres)) {
        Pessoa p = desenfileirar(&mulheres);
        printf("%s\n", p.nome);
    }
}

// Programa principal
int main() {

    Pessoa chegadas[] = {
        {'H', "Joao"},
        {'H', "Pedro"},
        {'M', "Maria"},
        {'H', "Lucas"},
        {'M', "Ana"},
        {'M', "Bia"},
        {'M', "Carla"}
    };

    int total = sizeof(chegadas) / sizeof(chegadas[0]);

    danceteria(chegadas, total);

    return 0;
}
