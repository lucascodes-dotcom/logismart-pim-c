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

#define MAX_ENTREGAS 100
#define MAX_ROTAS 10
#define MAX_DIAS 7

/* Cada posicao do vetor entregas guarda os dados de uma entrega. */
typedef struct {
    int codigo;
    char cliente[60];
    char destino[60];
    int rota;
    float valorFrete;
    int status; /* 0 = pendente, 1 = entregue, 2 = ocorrencia */
} Entrega;

/* Prototipos: tornam claro quais funcoes o programa possui. */
void limparEntrada(void);
void limparTela(void);
void pausar(void);
int lerInteiro(const char *mensagem, int minimo, int maximo);
float lerFloat(const char *mensagem, float minimo);
void lerTexto(const char *mensagem, char texto[], int tamanho);
void exibirMenu(void);
void cadastrarEntrega(Entrega entregas[], int *quantidade);
void listarEntregas(const Entrega entregas[], int quantidade);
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
        opcao = lerInteiro("Escolha uma opcao: ", 0, 5);

        switch (opcao) {
            case 1:
                cadastrarEntrega(entregas, &quantidade);
                break;
            case 2:
                listarEntregas(entregas, quantidade);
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

void limparEntrada(void) {
    int caractere;
    /* while: descarta caracteres restantes depois de uma entrada invalida. */
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* Corpo vazio: apenas consome a entrada. */
    }
}

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar(void) {
    char tecla[2];
    printf("\nPressione Enter para limpar a tela e voltar ao menu...");
    fgets(tecla, sizeof(tecla), stdin);
    limparTela();
}
int lerInteiro(const char *mensagem, int minimo, int maximo) {
    int valor;
    int itensLidos;

    while (1) {
        printf("%s", mensagem);
        itensLidos = scanf("%d", &valor);
        limparEntrada();

        if (itensLidos != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");
            continue; /* volta ao inicio do while sem executar o restante */
        }
        if (valor < minimo || valor > maximo) {
            printf("Digite um valor entre %d e %d.\n", minimo, maximo);
            continue;
        }
        return valor;
    }
}

float lerFloat(const char *mensagem, float minimo) {
    float valor;
    int itensLidos;

    while (1) {
        printf("%s", mensagem);
        itensLidos = scanf("%f", &valor);
        limparEntrada();

        if (itensLidos == 1 && valor >= minimo) {
            return valor;
        }
        printf("Digite um valor numerico maior ou igual a %.2f.\n", minimo);
    }
}

void lerTexto(const char *mensagem, char texto[], int tamanho) {
    printf("%s", mensagem);
    fgets(texto, tamanho, stdin);
    texto[strcspn(texto, "\n")] = '\0'; /* remove a quebra de linha */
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
    nova.valorFrete = lerFloat("Valor do frete: R$ ", 0.0f);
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

void listarEntregas(const Entrega entregas[], int quantidade) {
    int i;

    if (quantidade == 0) {
        printf("\nNenhuma entrega cadastrada.\n");
        return;
    }

    printf("\n--- Entregas cadastradas ---\n");
    /* for: percorre o vetor de entregas por indice. */
    for (i = 0; i < quantidade; i++) {
        printf("Cod.: %d | Cliente: %s | Destino: %s\n",
               entregas[i].codigo, entregas[i].cliente, entregas[i].destino);
        printf("Rota: %d | Frete: R$ %.2f | Status: %s\n\n",
               entregas[i].rota, entregas[i].valorFrete,
               textoStatus(entregas[i].status));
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
    float faturamento = 0.0f;
    float percentualEntregue;

    if (quantidade == 0) {
        printf("\nNao ha dados para o relatorio.\n");
        return;
    }

    for (i = 0; i < quantidade; i++) {
        if (entregas[i].status == 1) {
            entregues++;
            faturamento += entregas[i].valorFrete;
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
    printf("Faturamento de entregas concluidas: R$ %.2f\n", faturamento);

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
        {1001, "Mercado Central", "Sao Paulo", 1, 120.50f, 1},
        {1002, "Farmacia Vida", "Campinas", 2, 85.00f, 0},
        {1003, "Loja Conecta", "Santos", 3, 150.75f, 2}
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





