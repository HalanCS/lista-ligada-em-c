// Halan William da Costa Sousa - GU3054071
// Maria Eduarda Machado Silva - GU3055469

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projetoFinal.h"

struct elemento{
    CLIENTE dados;
    struct elemento *prox;
};



// criacao da lista
LISTA *criaLista(){
    LISTA *li;
    li = (LISTA*) malloc(sizeof(LISTA));
    if(li != NULL){
        *li = NULL;
    }
    return li;
}

void abortaPrograma(){
    printf("Erro na alocacao de memoria, programa sera encerrado...\n\n\n");
    exit(1);
}

// liberacao da lista

void apagaLista(LISTA *li){
if(li != NULL){
    ELEM *no;
        while((*li) != NULL){
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}


// tamanho da lista
int tamanhoLista(LISTA *li){
    if (li == NULL){
        abortaPrograma();
    }
    int acum = 0;
    ELEM *no = *li;
    while(no != NULL){
        acum++;
        no = no->prox;
    }
    return acum;
}

// funcao para lista vazia
int listaVazia(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    if(*li == NULL){
        return 1;
    }
    return 0;
}

// funcao para coletar dados
CLIENTE coletaDados(){
    CLIENTE cli;
    printf("Digite abaixo as informacoes do cliente\n\n");
    printf("Digite o codigo do cliente: ");
    scanf("%d", &cli.codigo);
    printf("Digite o nome do cliente: ");
    getchar();
    fgets(cli.nome, sizeof(cli.nome), stdin);
    printf("Digite a empresa: ");
    fgets(cli.empresa, sizeof(cli.empresa), stdin);
    printf("Digite o departamento: ");
    fgets(cli.departamento, sizeof(cli.departamento), stdin);
    printf("Digite o telefone: ");
    scanf("%d", &cli.telefone);
    printf("Digite o celular: ");
    scanf("%lld", &cli.celular);
    printf("Digite o email: ");
    getchar();
    fgets(cli.email, sizeof(cli.email), stdin);
    return cli;
}

// verifica duplicidade na insercao
int verificaDuplas(LISTA *li, CLIENTE cli){
    if(li == NULL){
        abortaPrograma();
    }
    ELEM *no = *li;
    while(no != NULL && no->dados.codigo != cli.codigo){
        // procura se ja ha na lista o codigo que foi informado, retornando de forma bool
        no = no->prox;
    }
    if(no == NULL){
        return 0;
    }else{
        return 1;
    }
}

// insercao ordenada
int insereOrdenado(LISTA *li, CLIENTE cli){
    if(li == NULL){
        abortaPrograma();
    }
    int duplicidade = verificaDuplas(li, cli);
    // se a funcao de verificacao retornar 1 entao essa funcao retorna 0 e para a insercao
    if (duplicidade){
        printf("\nEvite dados duplicados.");
        return 0;
    }
    ELEM *no = (ELEM*) malloc(sizeof(ELEM));
    if(no == NULL){
        return 0;
    }
    no->dados = cli;
    if(listaVazia(li)){
        no->prox = (*li);
        *li = no;
        return cli.codigo;
    } else {
        ELEM *ant, *atual = *li;
        while(atual != NULL && atual->dados.codigo < cli.codigo){
            ant = atual;
            atual = atual->prox;
        }
        if(atual == *li){
            no->prox = (*li);
            *li = no;
        } else {
            no->prox = ant->prox;
            ant->prox = no;
        }
        return cli.codigo;
    }
}
// printa um cliente
void printaCliente(ELEM *no){
    printf("_____________________________________\n");
    printf("Codigo: %d\n", no->dados.codigo);
    printf("Nome: %s", no->dados.nome);
    printf("Empresa: %s", no->dados.empresa);
    printf("Departamento: %s", no->dados.departamento);
    printf("Telefone: %d\n", no->dados.telefone);
    printf("Celular: %lld\n", no->dados.celular);
    printf("Email: %s", no->dados.email);
    printf("_____________________________________\n\n\n");;
}
// exibicao da lista completa
void exibeLista(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    ELEM *no = *li;
    while(no != NULL){
        printaCliente(no);
        no = no->prox;
    }
}

// remocao ordenada
int removeOrdenado(LISTA *li, int cod){
    int codigo;
    if(li == NULL){
        abortaPrograma();
    }
    ELEM *ant, *no = *li;
    while(no != NULL && no->dados.codigo != cod){
        ant = no;
        no = no->prox;
    }
    if( no == NULL){
        return 0;
    }
    if (no == *li){
        *li = no->prox;
    } else {
        ant->prox = no->prox;
    }
    codigo = no->dados.codigo;
    free(no);
    return codigo;
}

// consulta por codigo
void consultaCodigo(LISTA *li, int codigo){
    if (li == NULL){
        abortaPrograma();
    }
    ELEM *no = *li;
    while(no != NULL && no->dados.codigo != codigo){
        // percorre a lista toda, procurando o codigo informado
        no = no->prox;
    }
    if(no == NULL){
        printf("\n\nErro! Codigo invalido...\n\n");
    }else{
        printaCliente(no);
    }
}


// consulta por nome

void consultaNome(LISTA *li, char *nome){
    if(li == NULL){
        abortaPrograma();
    }


    ELEM *no = *li;
    char nome_copia[50];
    strlwr(nome);
    while(no != NULL){
        strcpy(nome_copia, no->dados.nome);
        strlwr(nome_copia);
        if(strstr(nome_copia, nome)){
            printaCliente(no);
        }
        no = no->prox;
    }
}
void editaCliente(LISTA *li, int codigo){
    if (li == NULL){
        abortaPrograma();
    }
    ELEM *no = *li;
    CLIENTE cli;
    int opcao;
    while(no != NULL && no->dados.codigo != codigo){
        no = no->prox;
    }
    getchar();
    do {
        system("cls");
        printf("\nQuais dados voce deseja alterar: ");
        printf("\n\t1. Empresa: %s", no->dados.empresa);
        printf("\t2. Departamento: %s", no->dados.departamento);
        printf("\t3. Telefone: %d", no->dados.telefone);
        printf("\n\t4. Celular: %lld", no->dados.celular);
        printf("\n\t5. Email: %s", no->dados.email);
        printf("\t6. Desejo encerrar a edicao!\n");
        scanf("%d", &opcao);
        getchar();
        switch(opcao){
            // switch para que seja possivel escolher o que o usuario ira editar
            case 1:
                system("cls");

                printf("\nDigite a nova empresa: ");
                fgets(cli.empresa, sizeof(cli.empresa), stdin);
                strcpy(no->dados.empresa, cli.empresa);
                break;
            case 2:
                system("cls");

                printf("\nDigite o novo departamento: ");
                fgets(cli.departamento, sizeof(cli.departamento), stdin);
                strcpy(no->dados.departamento, cli.departamento);

                break;
            case 3:
                system("cls");

                printf("\nDigite o novo numero de telefone: ");
                scanf("%d", &cli.telefone);
                no->dados.telefone = cli.telefone;
                getchar();

                break;
            case 4:
                system("cls");

                printf("\nDigite o novo numero de celular: ");
                scanf("%lld", &cli.celular);
                no->dados.celular = cli.celular;
                getchar();

                break;
            case 5:
                system("cls");

                printf("\nDigite o novo email: ");
                fgets(cli.email, sizeof(cli.email), stdin);
                strcpy(no->dados.email, cli.email);

                break;
            case 6:
                system("cls");
                printf("Retornando a execucao normal!\n");
                printaCliente(no);
                break;
            default:
                system("cls");
                printf("\nOpcao invalida!\n");
                system("pause");
        }
    } while(opcao != 6);

}

// funcao de leitura do arquivo
int leituraArquivo(FILE *f, LISTA *li){
    int count = 0, x;
    CLIENTE cli;

    f = fopen("lista_de_clientes.txt", "rb");
    if(f == NULL){
        return 0;
        // exit(1);
    }
    while(fread(&cli, sizeof(CLIENTE), 1, f)){ // enquanto o fread estiver retornando valor 1 o loop funciona
        x = insereOrdenado(li, cli);
        if(x){
            count++;
        }else{
            printf("\n\nNao foi possivel realizar a leitura.");
            system("pause");
        }
    }
    fclose(f);
    return count;
}

int salvarArquivo(LISTA *li){
    FILE *f = fopen("lista_de_clientes.txt", "wb");
     if(f == NULL){
        return 0;
        // exit(1);
    }
    int count = 0;
    ELEM *no = *li;
    while(no!= NULL){ // percorre a lista toda
        fwrite(&no->dados, sizeof(CLIENTE), 1, f);
        count++;
        no = no->prox;
    }
    fclose(f);
    return count;
}
