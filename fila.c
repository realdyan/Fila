#include <stdio.h>
#include <stdlib.h>

// -- Estrutura Pessoa --
typedef struct{
    char nome[30];
    int idade;
} Pessoa;

// Definição ara tamanho maximo da fila
#define MAX 5

// -- Estrutura Fila
typedef struct {
    Pessoa itens[MAX];
    int inicio;
    int fim;
    int total;   
} Fila;

void inicilizarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaCheia(Fila *f) {
    return f->total == MAX;
}

int filaVazia(Fila *f) {
    return f->total == 0;
}

void inserir(Fila *f, Pessoa p) {
    if (f->total == MAX) {
        printf("Filha cheia. Não é possivel inserir.\n");
        return;
    }

    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % MAX;
    f->total++;
}


void remover(Fila *f, Pessoa *p) {
    if (filaVazia(f)) {
        printf("Fila vazia. Não é possivel remover.\n");
        return;
    }
    *p = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % MAX;
    f->total--;
}


void mostrarFila(Fila *f) {
    printf("Fila: ");

    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAX) {
        printf("[%s, %d] ", f->itens[idx].nome, f->itens[idx].idade);
    }
    printf("\n");
}


// =============== FUNÇÃO PRINCIPAL ===============
int main(){
    Fila f;
    inicilizarFila(&f); // Inicializa a fila

    Pessoa p1 = {"João", 25};
    Pessoa p2 = {"Alberto", 35};

    // Insere algumas pessoas na fila
    inserir(&f, p1);
    inserir(&f, p2);

    mostrarFila(&f); // Mostra a fila antes da remoção

    // Remove uma pessoa da fila
    Pessoa removida;
    remover(&f, &removida); // Aqui usamos a função de remoção
    printf("Pessoa removida: %s, %d\n", removida.nome, removida.idade);

    mostrarFila(&f); // Mostra a fila após a remoção

    return 0;
}