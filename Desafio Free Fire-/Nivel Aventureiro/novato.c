#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ITENS 20
#include <ctype.h>


typedef struct {
  char nome[30];
  char tipo[20];
  int quantidade;
  int prioridade;
} Item;
 

struct No {
  Item dados;
  struct No* proximo;
};

int totalItems = 0;
struct No *primeiro = NULL;
char status[30] = "Não Ordenado";
int resOpt;
int menu() {
  printf("\n==============================================\n");
  printf("   PLANO DE FUGA - CÓDIGO DA ILHA (NIVEL MESTRE)\n");
  printf("================================================\n");
  printf("Itens na Mochila: %d/%d\n", totalItems, MAX_ITENS);
  printf("Status da Ordenacao por Nome: %s \n", status);

  printf("1. Adicionar Componente\n");
  printf("2. Remover Componente\n");
  printf("3. Listar Componenetes (inventario)\n");
  printf("4. Organizar Mochila (Ordenar Componentes)\n");
  printf("5. Busca binaria por Componente-Chave (por nome)\n");
  printf("0. ATIVAR TORRE DE FUGA (sair)\n");
  printf("--------------------------\n");
  printf("Escolha uma opção: ");
  scanf("%d", &resOpt);
  return resOpt;
}
void adicionarItem(struct No **inicio) {
    if (totalItems >= MAX_ITENS) {
        printf("Mochila cheia! Não é possível adicionar mais itens.\n");
        return;
    }

    struct No *novo = (struct No*)malloc(sizeof(struct No));

    printf("--- Adicionar Novo Item --- \n");
    printf("Nome do Item: ");
    scanf("%s", novo->dados.nome);
    printf("Tipo do Item (arma, municao, cura, etc...): ");
    scanf("%s", novo->dados.tipo);
    printf("Quantidade: ");
    scanf("%d", &novo->dados.quantidade);
    printf("Prioridade da Montagem (1-5): \n");
    scanf("%d", &novo->dados.prioridade);

    novo->proximo = *inicio;
    *inicio = novo;
    totalItems++;

    printf("Componente '%s' adicionado!\n", novo->dados.nome);
}

int resOrdenacao;
void removerItem(struct No **inicio) {
    if (*inicio == NULL) {
        printf("A mochila já está vazia. Nada a remover\n");
        return;
    }

    char itemRemovido[30];
    printf("--- Remover Item --- \n");
    printf("Digite o nome do item a ser removido: ");
    scanf("%s", itemRemovido);

    struct No *atual = *inicio, *anterior = NULL;

    while (atual != NULL && strcmp(atual->dados.nome, itemRemovido) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Item '%s' não encontrado na mochila.\n", itemRemovido);
        return;
    }

    if (anterior == NULL) {
        *inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    totalItems--;
    printf("Item '%s' removido com sucesso!\n", itemRemovido);
}
void ordenarPorNome(struct No *inicio) { //bubble sort
    if (inicio == NULL) return;

    struct No *i, *j;
    for (i = inicio; i != NULL; i = i->proximo) {
        for (j = i->proximo; j != NULL; j = j->proximo) {
            if (strcmp(i->dados.nome, j->dados.nome) > 0) {
                Item temp = i->dados;
                i->dados = j->dados;
                j->dados = temp;
            }
        }
    }
    printf("Mochila ordenada por nome!\n");
}
void ordenarPorPrioridade(struct No *inicio) {
    if (inicio == NULL) return;

    struct No *i, *j;
    for (i = inicio; i != NULL; i = i->proximo) {
        for (j = i->proximo; j != NULL; j = j->proximo) {
            if (i->dados.prioridade < j->dados.prioridade) {
                Item temp = i->dados;
                i->dados = j->dados;
                j->dados = temp;
            }
        }
    }
    printf("Mochila ordenada por prioridade!\n");
}
void listarItens(struct No *inicio) {
    if (inicio == NULL) {
        printf("A mochila está vazia\n");
        return;
    }

    printf("--- ITENS NA MOCHILA (%d/%d) --- \n", totalItems, MAX_ITENS);
    printf("Status da Ordenacao por Nome: %s", status);
    printf("NOME            | TIPO            | QUANTIDADE            | PRIORIDADE            |\n");
    printf("-----------------------------------------------------------------------------------\n");

    struct No *atual = inicio;
    while (atual != NULL) {
        printf("%-15s | %-15s | %d                     | %d\n",
           atual->dados.nome,
           atual->dados.tipo,
           atual->dados.quantidade,
           atual->dados.prioridade);
        atual = atual->proximo;
    }
}
int buscaBinaria(Item vetor[], int n, char chave[]){
   int esquerda = 0, direita = n - 1;
   while (esquerda <= direita){
    int meio = (direita + esquerda) /2;
    int cmp = strcmp(chave,vetor[meio].nome);
    if(cmp == 0) return meio;
    else if(cmp<0) direita = meio -1;
    else esquerda = meio + 1;
   }
   return -1;
  }
void ordenarPorTipo(struct No *inicio) {
    if (inicio == NULL) return;

    struct No *i, *j;
    for (i = inicio; i != NULL; i = i->proximo) {
        for (j = i->proximo; j != NULL; j = j->proximo) {
            // cópias temporárias para comparação case-insensitive
            char tipo1[20], tipo2[20];
            strcpy(tipo1, i->dados.tipo);
            strcpy(tipo2, j->dados.tipo);

            for (int k = 0; tipo1[k]; k++) tipo1[k] = tolower((unsigned char)tipo1[k]);
            for (int k = 0; tipo2[k]; k++) tipo2[k] = tolower((unsigned char)tipo2[k]);

            if (strcmp(tipo1, tipo2) > 0) {
                Item temp = i->dados;
                i->dados = j->dados;
                j->dados = temp;
            }
        }
    }
    printf("Mochila ordenada por tipo!\n");
}
  void estrategiaIOrganizacao(){
    printf("--- Estrategia de Organizacao --- \n");
    printf("Como deseja ordenar os componentes?\n");
    printf("1. Por Nome (Ordem Alfabética)\n");
    printf("2. Por Tipo\n");
    printf("3. Por Prioridade de Montagem\n");
    printf("0. Cancelar\n");
    printf("Escolha o criterio: ");
    scanf("%d", &resOrdenacao);

    switch (resOrdenacao)
    {
    case 1:
        ordenarPorNome(primeiro);
        strcpy(status,"Ordenado Por Nome");
        break;
    case 2 :
        ordenarPorTipo(primeiro);
       strcpy(status,"Ordenado Por Tipo");
        break;
    case 3:
        ordenarPorPrioridade(primeiro);
        strcpy(status,"Ordenado Por Prioridade");
    break;
    default:
        break;
    }
}
void buscarItem(struct No *inicio){
    if(inicio == NULL){
        printf("A mochila está vazia!\n");
        return;
    }

    // Copiar lista encadeada para vetor
    Item vetor[MAX_ITENS];
    int n = 0;
    struct No *atual = inicio;
    while(atual != NULL){
        vetor[n++] = atual->dados;
        atual = atual->proximo;
    }

    // Ordenar vetor
    for(int i = 0; i < n-1; i++){
        for(int j = i+1; j < n; j++){
            if(strcmp(vetor[i].nome, vetor[j].nome) > 0){
                Item tmp = vetor[i];
                vetor[i] = vetor[j];
                vetor[j] = tmp;
            }
        }
    }

    // Buscar item
    char chave[30];
    printf("--- Busca Binaria por Componente-Chave ---\n");
    printf("Nome do componentea buscar:  ");
    scanf("%s", chave);

    int pos = buscaBinaria(vetor, n, chave);
    if(pos != -1){
        printf("--- Componente-Chave Encontrado! ---\n");
        printf("Nome: %s, Tipo: %s, Qtd: %d, Prio: %d\n",
               vetor[pos].nome, vetor[pos].tipo, vetor[pos].quantidade, vetor[pos].prioridade);
    } else {
        printf("Item '%s' não encontrado!\n", chave);
    }
}


int main() {
  menu();

  while (resOpt != 0) {
    switch (resOpt) {
      case 1:
        adicionarItem(&primeiro);
        break;
      case 2:
        removerItem(&primeiro);
        break;
      case 3:
        
        listarItens(primeiro);
        break;
      case 4:
      estrategiaIOrganizacao();
      
      break;
      
      case 5: 
    if(resOrdenacao != 0){  // se algum tipo de ordenação foi feita
        if(resOrdenacao == 1){ // só permite busca binária se for por nome
            buscarItem(primeiro);
        } else {
            printf("ALERTA: A busca binaria só funciona se a mochila estiver ordenada por NOME!\n");
        }
    } else {
        printf("ALERTA: Você precisa ordenar a mochila primeiro!\n");
    }
    break;  // o break do case deve vir aqui, fora dos ifs
    }
    printf("--------------------------------------------------\n");
    printf("Pressione Enter para continuar...\n");
    getchar();
    getchar();
    menu();
  }
  printf("saindo...\n");

  return 0;
}
