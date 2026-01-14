// Halan William da Costa Sousa - GU3054071
// Maria Eduarda Machado Silva - GU3055469


// criacao do tipo que guardara as informacoes
typedef struct cliente{
    int codigo;
    char nome[50];
    char empresa[20];
    char departamento[20];
    int telefone;
    long long int celular;
    char email[100];
}CLIENTE;

// definicao do tipo LISTA (é um ponteiro pro tipo)
typedef struct elemento *LISTA;

typedef struct elemento ELEM;

// funcao de criacao da lista
LISTA *criaLista();

// funcao de abortar programa
void abortaPrograma();

// liberacao da lista
void apagaLista(LISTA *li);

// tamanho da lista
int tamanhoLista(LISTA *li);

// funcao para lista vazia
int listaVazia(LISTA *li);

// funcao para coletar dados
CLIENTE coletaDados();

// verifica duplicidade na insercao
int verificaDuplas(LISTA *li, CLIENTE cli);

// insercao ordenada
int insereOrdenado(LISTA *li, CLIENTE cli);

// funcao para printar um cliente
void printaCliente(ELEM *no);

// exibicao da lista completa
void exibeLista(LISTA *li);

// remocao ordenada
int removeOrdenado(LISTA *li, int cod);

// consulta por codigo
void consultaCodigo(LISTA *li, int codigo);

// consulta por nome
void consultaNome(LISTA *li, char *nome);

// edicao de um cliente
void editaCliente(LISTA *li, int codigo);

// leitura de arquivo
int leituraArquivo(FILE *f, LISTA *li);

//salvar o arquivo
int salvarArquivo(LISTA *li);
