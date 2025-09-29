#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define tamanho 113
typedef enum { ATIVO, DELETADO } Status;

typedef struct livro {
  int id;
  char titulo[100];
  char autor[81];
  char genero[25];
  Status status;
} livro;

int funcao_esp(int id) { return (id % tamanho); }

livro *inserir(livro *hash[], int id, char titulo[], char autor[],
               char genero[]) {
  int posicao = funcao_esp(id);
  int tentativas = 0;

  while (hash[posicao] != NULL && hash[posicao]->status != DELETADO &&
         tentativas < tamanho) {
    if (hash[posicao]->id == id) {
      strcpy(hash[posicao]->titulo, titulo);
      strcpy(hash[posicao]->autor, autor);
      strcpy(hash[posicao]->genero, genero);
      return hash[posicao];
    }
    posicao = (posicao + 1) % tamanho;
    tentativas++;
  }

  if (tentativas == tamanho) {
    printf("Tabela cheia, não foi possível inserir o ID %d\n", id);
    return NULL;
  }

  if (hash[posicao] != NULL && hash[posicao]->status == DELETADO) {
    hash[posicao]->id = id;
    strcpy(hash[posicao]->titulo, titulo);
    strcpy(hash[posicao]->autor, autor);
    strcpy(hash[posicao]->genero, genero);
    hash[posicao]->status = ATIVO;

    return hash[posicao];
  }

  hash[posicao] = (livro *)malloc(sizeof(livro));
  if (!hash[posicao]) {
    printf("Erro ao alocar memória para o ID %d", id);
    return NULL;
  }
  hash[posicao]->id = id;
  strcpy(hash[posicao]->titulo, titulo);
  strcpy(hash[posicao]->autor, autor);
  strcpy(hash[posicao]->genero, genero);
  hash[posicao]->status = ATIVO;

  return hash[posicao];
}

void remover(livro *hash[], int id) {
  int posicao = funcao_esp(id);
  int tentativas = 0;
  while (hash[posicao] != NULL) {
    if (hash[posicao]->id == id && tentativas < tamanho) {
      hash[posicao]->status = DELETADO;
      printf("ID %d excluído na posição %d\n\n", id, posicao);
      return;
    }
    posicao = (posicao + 1) % tamanho;
    tentativas++;
  }
  printf("ID %d não encontrado\n\n", id);
}

livro *buscar(livro *hash[], int id) {
  int posicao = funcao_esp(id);
  int tentativas = 0;
  while (hash[posicao] != NULL && tentativas < tamanho) {
    if (hash[posicao]->id == id && hash[posicao]->status != DELETADO) {
      printf("ID %d foi encontrado na posição %d\n\n", id, posicao);
      return hash[posicao];
    }
    posicao = (posicao + 1) % tamanho;
    tentativas++;
  }
  printf("ID %d não encontrado\n\n", id);
  return NULL;
}

void imprimir(livro *hash[]) {
  for (int i = 0; i < tamanho; i++) {
    if (hash[i] != NULL && hash[i]->status != DELETADO) {
      printf("Posição: %d | ID: %d | Título: %s | Autor: %s | Gênero: %s\n", i,
             hash[i]->id, hash[i]->titulo, hash[i]->autor, hash[i]->genero);
    }
  }
}

int tamanho_tabela(livro *hash[]) {
  int contador = 0;
  int total = 0;
  while (contador < tamanho) {
    if (hash[contador] != NULL && hash[contador]->status != DELETADO) {
      total++;
    }
    contador++;
  }
  printf("O número de chaves na tabela é %d\n\n", total);
  return total;
}

int main() {
  livro *tabela_hash[tamanho] = {NULL};

  inserir(tabela_hash, 1, "Fair Tale", "Sebastian", "Fantasia");
  inserir(tabela_hash, 3, "Batman Adventures", "Robert", "Hero story");
  inserir(tabela_hash, 5, "Rock and Go", "Saimon", "Novel");
  inserir(tabela_hash, 114, "The Story of Science", "Barry", "Education");
  inserir(tabela_hash, 3, "Batman and Friends", "Peter", "Hero story");

  remover(tabela_hash, 1);
  buscar(tabela_hash, 1);
  tamanho_tabela(tabela_hash);

  imprimir(tabela_hash);

  for (int i = 0; i < tamanho; i++) {
    if (tabela_hash[i] != NULL) {
      free(tabela_hash[i]);
    }
  }

  return 0;
}
