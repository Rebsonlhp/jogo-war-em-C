#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIZINHOS 5

// Estrutura que representa um território
typedef struct Territorio {
    char nome[50];
    int exercitos;
    int dono; // número do jogador dono do território
    struct Territorio* vizinhos[MAX_VIZINHOS]; 
    int num_vizinhos;
} Territorio;

// Função para criar um novo território dinamicamente
Territorio* criaTerritorio(const char* nome, int exercitos, int dono) {
    Territorio* t = (Territorio*) malloc(sizeof(Territorio)); // aloca memória
    if (t == NULL) {
        printf("Erro ao alocar memória!\n");
        exit(1);
    }

    // Copia o nome de forma segura
    strncpy(t->nome, nome, sizeof(t->nome));
    t->nome[sizeof(t->nome) - 1] = '\0'; // garante o fim da string

    t->exercitos = exercitos;
    t->dono = dono;
    t->num_vizinhos = 0;

    // Inicializa os ponteiros de vizinhos com NULL
    for (int i = 0; i < MAX_VIZINHOS; i++) {
        t->vizinhos[i] = NULL;
    }

    return t;
}

// Função para conectar dois territórios como vizinhos
void adicionaVizinho(Territorio* a, Territorio* b) {
    if (a->num_vizinhos < MAX_VIZINHOS) {
        a->vizinhos[a->num_vizinhos] = b;
        a->num_vizinhos++;
    }
    if (b->num_vizinhos < MAX_VIZINHOS) {
        b->vizinhos[b->num_vizinhos] = a;
        b->num_vizinhos++;
    }
}

// Função para exibir as informações de um território
void exibeTerritorio(Territorio* t) {
    printf("Território: %s\n", t->nome);
    printf("Exércitos: %d\n", t->exercitos);
    printf("Dono: Jogador %d\n", t->dono);
    printf("Vizinhos: ");
    for (int i = 0; i < t->num_vizinhos; i++) {
        printf("%s ", t->vizinhos[i]->nome);
    }
    printf("\n\n");
}

// Função para liberar memória
void liberaTerritorio(Territorio* t) {
    free(t);
}

int main() {
    // Criação de alguns territórios
    Territorio* brasil = criaTerritorio("Brasil", 5, 1);
    Territorio* argentina = criaTerritorio("Argentina", 3, 2);
    Territorio* chile = criaTerritorio("Chile", 2, 2);

    // Conexões (vizinhanças)
    adicionaVizinho(brasil, argentina);
    adicionaVizinho(brasil, chile);

    // Exibição
    exibeTerritorio(brasil);
    exibeTerritorio(argentina);
    exibeTerritorio(chile);

    // Liberação de memória
    liberaTerritorio(brasil);
    liberaTerritorio(argentina);
    liberaTerritorio(chile);

    return 0;
}

