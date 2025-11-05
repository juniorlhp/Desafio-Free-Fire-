#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ITENS 10
//definição da struct
typedef struct { //tipo de dado
  char nome[30];
  char tipo[20];
  int quantidade;
} Item;

Item mochila[MAX_ITENS]; //criação de um array que cabem 10 vetores

int totalItems = 0; //total itens começa com valor 0
int resOpt;
char itemRemovido[20];

void adicionarItem(){//função de adicionar item
  if (totalItems >= MAX_ITENS) { // verificação para ver se a mochila está cheia
        printf("Mochila cheia!\n");
    };


  
  //print das perguntas
  //aqui ele acessa cada item e armazena em suas devidas posições
    printf("--- Adicionar Novo Item --- \n");
    printf("Nome do Item: ");
    scanf("%s", mochila[totalItems].nome);
    printf("Tipo do Item (arma, municao, cura, etc...):");
    scanf("%s", mochila[totalItems].tipo);
    printf("Quantidade: ");
    scanf("%d", &mochila[totalItems].quantidade);
    printf("Item '%s' adicionado com sucesso!\n", mochila[totalItems].nome);
    
    printf("\n");
    printf("\n");

  totalItems++; //incrementando


    printf("--- ITENS NA MOCHILA (%d/%d) ---\n", totalItems,MAX_ITENS);
    printf("--------------------------------------------------\n");
    printf("NOME            |TIPO                |QUANTIDADE\n");
    printf("--------------------------------------------------\n");

     for (int i = 0; i < totalItems; i++) { //printa todos os itens sequencialmente até o total que tem
    printf("%s           | %s               |%d\n", mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
   
    
};
void removerItem(){//função de remover item
  if(totalItems == 0){
    printf("A mochila ja está vazia. Nada a remover\n");
    return;
  }
  printf("--- Remover Item --- \n");
  printf("Digite o nome do item a ser removido: ");
  scanf("%s", itemRemovido);

  int encontrado = 0;
  for(int i = 0; i < totalItems; i++){
    if(strcmp(itemRemovido, mochila[i].nome) == 0){
      for(int j = i; j < totalItems - 1; j++){
        mochila[j] = mochila[j+1];
      };
      totalItems--;
      printf("Item '%s' removido com sucesso!\n",itemRemovido);
      encontrado = 1;
      break;
    }
  }
  if(!encontrado){
    printf("Item '%s' não encontrado na mochila. \n", itemRemovido);
  }
};
void listarItens(){
  if(totalItems == 0){
    printf("A mochila está vazia!\n");
  }
  printf("--- ITENS NA MOCHILA (%d/%d) ---\n", totalItems,MAX_ITENS);
    printf("--------------------------------------------------\n");
    printf("NOME            |TIPO                |QUANTIDADE\n");
    printf("--------------------------------------------------\n");

     for (int i = 0; i < totalItems; i++) { //printa todos os itens sequencialmente até o total que tem
    printf("%s           | %s               |%d\n", mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}
void menu(){
  printf("===========================\n");
  printf("   MOCHILA DE SOBREVIVÊNCIA - CÓDIGO DA ILHA\n  ");
  printf("===========================\n");
  printf("Itens na Mochila: %d/10",totalItems);

  printf("\n");

  printf("1. Adicionar Item (Loot)\n");
  printf("2. Remover Item\n");
  printf("3. Listar Itens na Mochila\n");
  printf("0. Sair\n");
  printf("--------------------------\n");
  printf("Escolha uma opção:\n");
  scanf("%d",&resOpt);
};

int main(){

  menu();

  while (resOpt != 0)
  {
    switch (resOpt)
  {
  case 1:
    adicionarItem();
    break;
  case 2:
    removerItem();  
    break;
  case 3:
    listarItens();
    break;
  default:
    break;
  }
 printf("--------------------------------------------------\n");

    printf("Pressione Enter para continuar...\n");
    getchar();
    getchar();
    menu();
  }
  printf("saindo...");
  
  return 0;
};