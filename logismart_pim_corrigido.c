/*
 * LogiSmart - modulo demonstrativo de Programacao Estruturada em C
 * PIM II - Analise e Desenvolvimento de Sistemas - UNIP
 *
 * Este programa simula o controle de entregas de uma empresa ficticia.
 * Ele foi escrito para fins academicos e usa estruturas basicas de C.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_ENTREGAS 100
#define MAX_ROTAS 10
#define MAX_DIAS 7

/* Cada posicao do vetor entregas guarda os dados de uma entrega. */
typedef struct {
    int codigo;
    char cliente[60];
    char destino[60];
    int rota;
    int freteCentavos;
    int status; /* 0 = pendente, 1 = entregue, 2 = ocorrencia */
} Entrega;

/* Prototipos: tornam claro quais funcoes o programa possui. */
void pausar(void);
int lerInteiro(const char *mensagem, int minimo, int maximo);
int lerFrete(void);
void lerTexto(const char *mensagem, char texto[], int tamanho);
void exibirMenu(void);
void desempenhoPorRota(const Entrega entregas[], int quantidade);
void cadastrarEntrega(Entrega entregas[], int *quantidade);
void listarEntregas(const Entrega entregas[], int quantidade, int rota);
void atualizarStatus(Entrega entregas[], int quantidade);
void exibirRelatorio(const Entrega entregas[], int quantidade);
void exibirMatrizOcupacao(const int ocupacao[MAX_ROTAS][MAX_DIAS]);
void carregarDadosExemplo(Entrega entregas[], int *quantidade,
                          int ocupacao[MAX_ROTAS][MAX_DIAS]);
const char *textoStatus(int status);

int main(void) {
    Entrega entregas[MAX_ENTREGAS]; /* vetor de registros */
    int ocupacao[MAX_ROTAS][MAX_DIAS] = {{0}}; /* matriz rota x dia */
    int quantidade = 0;
    int opcao;

    carregarDadosExemplo(entregas, &quantidade, ocupacao);

    /* do-while: o menu aparece pelo menos uma vez. */
    do {
        exibirMenu();
        opcao = lerInteiro("Escolha uma opcao: ", 0, 7);

        switch (opcao) {
            case 1:
                cadastrarEntrega(entregas, &quantidade);
                break;
            case 2:
                listarEntregas(entregas, quantidade, 0);
                break;
            case 3:
                atualizarStatus(entregas, quantidade);
                break;
            case 4:
                exibirRelatorio(entregas, quantidade);
                break;
            case 5:
                exibirMatrizOcupacao(ocupacao);
                break;
            case 6:
                desempenhoPorRota(entregas, quantidade);
                break;
            case 7:
                listarEntregas(entregas, quantidade, lerInteiro("Rota (1 a 10): ", 1, MAX_ROTAS));
                break;
            case 0:
                printf("\nEncerrando o LogiSmart. Ate logo!\n");
                break;
        }

        /* O resultado permanece visivel antes de voltar ao menu. */
        if (opcao != 0) {
            pausar();
        }
    } while (opcao != 0);

    return 0;
}

/* Consome uma linha inteira, mesmo se ela ultrapassar a capacidade do campo. */
static int lerLinha(const char *mensagem, char *texto, int tamanho) {
    int c, n = 0, excedeu = 0;
    fputs(mensagem, stdout);
    fflush(stdout);
    while ((c = getchar()) != '\n' && c != EOF) {
        if (c == '\r') continue;
        if (n < tamanho - 1 && c != 0) texto[n++] = (char)c;
        else excedeu = 1;
    }
    if (ferror(stdin)) exit(EXIT_FAILURE);
    if (c == EOF && n == 0 && !excedeu) exit(EXIT_SUCCESS);
    if (excedeu) return 0;
    while (n && isspace((unsigned char)texto[n-1])) n--;
    texto[n] = '\0';
    int inicio = 0;
    while (isspace((unsigned char)texto[inicio])) inicio++;
    memmove(texto, texto + inicio, n - inicio + 1);
    return texto[0] != '\0';
}

void pausar(void) {
    char linha[2];
    lerLinha("\nPressione Enter para voltar ao menu...", linha, sizeof linha);
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[64], *fim;
    for (;;) {
        if (lerLinha(mensagem, linha, sizeof linha)) {
            errno = 0;
            long valor = strtol(linha, &fim, 10);
            if (!errno && *fim == '\0' && valor >= minimo && valor <= maximo)
                return (int)valor;
        }
        printf("Digite um inteiro de %d a %d.\n", minimo, maximo);
    }
}

/* Aritmetica inteira evita erros de arredondamento na soma dos fretes. */
static int converterCentavos(const char *p) {
    int reais = 0, centavos = 0;
    if (!isdigit((unsigned char)*p)) return -1;
    while (isdigit((unsigned char)*p)) {
        int digito = *p++ - '0';
        if (reais > (INT_MAX - digito) / 10) return -1;
        reais = reais * 10 + digito;
    }
    if (*p == ',' || *p == '.') {
        p++;
        if (!isdigit((unsigned char)*p)) return -1;
        centavos = (*p++ - '0') * 10;
        if (isdigit((unsigned char)*p)) centavos += *p++ - '0';
    }
    if (*p || reais > (INT_MAX - centavos) / 100) return -1;
    return reais * 100 + centavos;
}

int lerFrete(void) {
    char linha[64];
    for (;;) {
        if (lerLinha("Valor do frete: R$ ", linha, sizeof linha)) {
            int valor = converterCentavos(linha);
            if (valor >= 0) return valor;
        }
        puts("Frete invalido. Exemplo: 12,50 ou 12.50.");
    }
}

void lerTexto(const char *mensagem, char texto[], int tamanho) {
    while (!lerLinha(mensagem, texto, tamanho))
        printf("Preencha o campo com ate %d bytes.\n", tamanho - 1);
}

void exibirMenu(void) {
    printf("\n========================================\n");
    printf("       LOGISMART - CONTROLE DE ENTREGAS\n");
    printf("========================================\n");
    printf("1 - Cadastrar entrega\n");
    printf("2 - Listar entregas\n");
    printf("3 - Atualizar status\n");
    printf("4 - Exibir relatorio\n");
    printf("5 - Exibir matriz de ocupacao das rotas\n");
    puts("6 - Desempenho por rota");
    puts("7 - Filtrar entregas por rota");
    printf("0 - Sair\n");
}

void cadastrarEntrega(Entrega entregas[], int *quantidade) {
    Entrega nova;

    if (*quantidade >= MAX_ENTREGAS) {
        printf("Limite de %d entregas atingido.\n", MAX_ENTREGAS);
        return;
    }

    printf("\n--- Cadastro de entrega ---\n");
    nova.codigo = 1000 + *quantidade + 1; /* operadores + e = */
    lerTexto("Cliente: ", nova.cliente, sizeof(nova.cliente));
    lerTexto("Destino: ", nova.destino, sizeof(nova.destino));
    nova.rota = lerInteiro("Rota (1 a 10): ", 1, MAX_ROTAS);
    nova.freteCentavos = lerFrete();
    nova.status = 0;

    entregas[*quantidade] = nova;
    (*quantidade)++;
    printf("Entrega %d cadastrada como PENDENTE.\n", nova.codigo);
}

const char *textoStatus(int status) {
    if (status == 1) {
        return "ENTREGUE";
    } else if (status == 2) {
        return "OCORRENCIA";
    }
    return "PENDENTE";
}

void listarEntregas(const Entrega entregas[], int quantidade, int rota) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhuma entrega cadastrada.\n");
        return;
    }

    printf("\n--- Entregas cadastradas ---\n");
    int exibidas = 0;
    for (i = 0; i < quantidade; i++) {
        if (rota != 0 && entregas[i].rota != rota) continue;
        exibidas++;
        printf("Cod.: %d | Cliente: %s | Destino: %s\n",
               entregas[i].codigo, entregas[i].cliente, entregas[i].destino);
        printf("Rota: %d | Frete: R$ %d,%02d | Status: %s\n\n",
               entregas[i].rota, entregas[i].freteCentavos / 100, entregas[i].freteCentavos % 100,
               textoStatus(entregas[i].status));
    }
    if (!exibidas) printf("Nenhuma entrega na rota %d.\n", rota);
}

void desempenhoPorRota(const Entrega entregas[], int quantidade) {
    /* Cada linha e uma rota. As colunas seguem os codigos de status. */
    int contagem[MAX_ROTAS][3] = {{0}};
    for (int i = 0; i < quantidade; i++) {
        contagem[entregas[i].rota - 1][entregas[i].status]++;
    }
    puts("\n--- Desempenho por rota ---");
    puts("Rota | Total | Entregues | Pendentes | Ocorrencias | Sucesso");
    for (int i = 0; i < MAX_ROTAS; i++) {
        int pendentes = contagem[i][0];
        int entregues = contagem[i][1];
        int ocorrencias = contagem[i][2];
        int total = pendentes + entregues + ocorrencias;
        if (!total) continue;
        printf("%4d | %5d | %9d | %9d | %11d | %6.1f%%\n",
               i + 1, total, entregues, pendentes, ocorrencias, 100.0 * entregues / total);
    }
}

void atualizarStatus(Entrega entregas[], int quantidade) {
    int codigo;
    int novoStatus;
    int i;

    if (quantidade == 0) {
        printf("\nCadastre uma entrega antes de atualizar o status.\n");
        return;
    }

    codigo = lerInteiro("\nCodigo da entrega: ", 1, 999999);
    for (i = 0; i < quantidade; i++) {
        if (entregas[i].codigo == codigo) {
            novoStatus = lerInteiro("Status (0-Pendente, 1-Entregue, 2-Ocorrencia): ", 0, 2);
            entregas[i].status = novoStatus;
            printf("Status da entrega %d atualizado para %s.\n",
                   codigo, textoStatus(novoStatus));
            break; /* entrega localizada: nao e preciso continuar procurando */
        }
    }

    if (i == quantidade) {
        printf("Entrega nao encontrada.\n");
    }
}

void exibirRelatorio(const Entrega entregas[], int quantidade) {
    int i;
    int pendentes = 0;
    int entregues = 0;
    int ocorrencias = 0;
    long long faturamento = 0;
    float percentualEntregue;

    if (quantidade == 0) {
        printf("\nNao ha dados para o relatorio.\n");
        return;
    }

    for (i = 0; i < quantidade; i++) {
        if (entregas[i].status == 1) {
            entregues++;
            faturamento += entregas[i].freteCentavos;
        } else if (entregas[i].status == 2) {
            ocorrencias++;
        } else {
            pendentes++;
            continue; /* pendentes nao entram no faturamento */
        }
    }

    percentualEntregue = (entregues * 100.0f) / quantidade;
    printf("\n--- Relatorio operacional ---\n");
    printf("Total de entregas: %d\n", quantidade);
    printf("Entregues: %d | Pendentes: %d | Ocorrencias: %d\n",
           entregues, pendentes, ocorrencias);
    printf("Percentual concluido: %.1f%%\n", percentualEntregue);
    printf("Faturamento de entregas concluidas: R$ %lld,%02lld\n", faturamento / 100, faturamento % 100);

    if (ocorrencias > 0) {
        printf("Atencao: existem ocorrencias que precisam de acompanhamento.\n");
    } else if (percentualEntregue == 100.0f) {
        printf("Excelente: todas as entregas foram concluidas.\n");
    } else {
        printf("Ha entregas pendentes para acompanhamento.\n");
    }
}

void exibirMatrizOcupacao(const int ocupacao[MAX_ROTAS][MAX_DIAS]) {
    int rota;
    int dia;
    const char *nomesDias[MAX_DIAS] = {"Seg", "Ter", "Qua", "Qui", "Sex", "Sab", "Dom"};

    printf("\n--- Matriz de ocupacao (quantidade prevista de entregas) ---\n");
    printf("Rota\\Dia");
    for (dia = 0; dia < MAX_DIAS; dia++) {
        printf(" %4s", nomesDias[dia]);
    }
    printf("\n");

    for (rota = 0; rota < MAX_ROTAS; rota++) {
        printf("%8d", rota + 1);
        for (dia = 0; dia < MAX_DIAS; dia++) {
            printf(" %4d", ocupacao[rota][dia]);
        }
        printf("\n");
    }
}

void carregarDadosExemplo(Entrega entregas[], int *quantidade,
                          int ocupacao[MAX_ROTAS][MAX_DIAS]) {
    int i;
    int j;
    Entrega exemplos[3] = {
        {1001, "Mercado Central", "Sao Paulo", 1, 12050, 1},
        {1002, "Farmacia Vida", "Campinas", 2, 8500, 0},
        {1003, "Loja Conecta", "Santos", 3, 15075, 2}
    };
    int ocupacaoInicial[MAX_ROTAS][MAX_DIAS] = {
        {12, 10, 14, 11, 15, 6, 2},
        {8, 9, 7, 12, 10, 4, 1},
        {15, 13, 16, 14, 18, 7, 3},
        {6, 8, 9, 7, 8, 3, 1},
        {10, 11, 12, 9, 13, 5, 2}
    };

    for (i = 0; i < 3; i++) {
        entregas[i] = exemplos[i];
    }
    *quantidade = 3;

    for (i = 0; i < MAX_ROTAS; i++) {
        for (j = 0; j < MAX_DIAS; j++) {
            ocupacao[i][j] = ocupacaoInicial[i][j];
        }
    }
}
