// Halan William da Costa Sousa - GU3054071
// Maria Eduarda Machado Silva - GU3055469

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projetoFinal.h"

int main(){
    FILE *f;
    char nome_consulta[50];
    int cod, x = 0;
    LISTA *li = NULL;
    if((li = criaLista()) == NULL){
        abortaPrograma();
    }
    x = leituraArquivo(f, li);
    if(x){
        printf("\n\nForam lidos %d estruturas de clientes.\n\n", x);
        system("pause");
    }else{
        printf("\nErro na leitura do arquivo!\n");
        system("pause");
    }

    int controle;
    do{
        system("cls");

        printf("\n\t____________________________________");
        printf("\n\t||                                ||");
        printf("\n\t||      SISTEMA DE CLIENTES       ||");
        printf("\n\t||________________________________||");
        printf("\n\t||                                ||");
        printf("\n\t||  1. Inserir novo cliente       ||");
        printf("\n\t||  2. Exibir lista de clientes   ||");
        printf("\n\t||  3. Consultar cliente por ID   ||");
        printf("\n\t||  4. Consultar cliente por nome ||");
        printf("\n\t||  5. Editar cliente             ||");
        printf("\n\t||  6. Remover cliente            ||");
        printf("\n\t||  7. Encerrar programa          ||");
        printf("\n\t||                                ||");
        printf("\n\t||________________________________||\n");
        scanf("%d", &controle);
        switch(controle){
            /* estamos utilizando o system cls e pause para
            exibicao de um menu mais limpo */
            case 1:
                system("cls");
                x = insereOrdenado(li,coletaDados());
                if(x){
                    printf("\nCliente %d inserido ordenamente com sucesso!\n", x);
                }else{
                    printf("\nNao foi possivel inserir ordenamente.\n");
                }
                system("pause");
                break;
            case 2:
                system("cls");
                exibeLista(li);
                system("pause");
                break;
            case 3:
                system("cls");
                printf("\nDigite o codigo do cliente que deseja consultar: ");
                scanf("%d", &cod);
                consultaCodigo(li, cod);
                system("pause");
                break;
            case 4:
                system("cls");
                printf("\nDigite o nome do cliente que voce procura: \n");
                getchar();
                fgets(nome_consulta, sizeof(nome_consulta), stdin);
                nome_consulta[strcspn(nome_consulta, "\n")] = '\0';

                consultaNome(li, nome_consulta);
                system("pause");
                break;
            case 5:
                system("cls");
                printf("\nDigite o codigo do cliente que deseja editar: ");
                scanf("%d", &cod);
                editaCliente(li, cod);
                system("pause");
                break;
            case 6:
                system("cls");
                printf("\nDigite o codigo do cliente que deseja remover: ");
                scanf("%d", &cod);
                x = removeOrdenado(li, cod);
                if(x){
                    printf("\nAluno %d removido ordenadamente com sucesso!\n", x);
                }else{
                    printf("\nNao foi possivel remover o aluno.\n");
                }
                system("pause");
                break;
            case 7:
                system("cls");
                x = tamanhoLista(li);
                printf("A lista foi encerrada com %d clientes\n", x);
                x = salvarArquivo(li);
                if(x){
                    printf("\n\nForam salvas %d estruturas.\n\n", x);
                }else{
                    printf("\n\nErro em salvar o arquivo\n\n");
                }
                printf("Encerrando programa... \n\n\n");
                exit(0);
                break;

            default:
                system("cls");
                printf("\nOpcao invalida!\n");
                system("pause");
        }
    }while(1);

    apagaLista(li);
    return 0;
}



