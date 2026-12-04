#ifndef GAMIFICACAO_H
#define GAMIFICACAO_H

#include <stdio.h>
#include <string.h>
#include <time.h>

#define FICHEIRO_PROGRESSO "progresso_tesouro.dat"
#define TOTAL_PISTAS 8
#define MAX_CODIGO_QR 30
#define MAX_OBRA_LOCAL 100
#define MAX_PISTA_TEXTO 200
#define MAX_ENTRADA_QR 50
#define SCANF_LARGURA_QR 49
#define STR(x) #x
#define XSTR(x) STR(x)

typedef enum { ESTADO_INATIVO = 0, ESTADO_ATIVO = 1 } EstadoFlag;
typedef enum { ACAO_CANCELAR = 0, ACAO_CONFIRMAR = 1 } ConfirmacaoAcao;
typedef enum { OPCAO_VOLTAR = 0, OPCAO_LER_QR = 1, OPCAO_CAMARA = 2, OPCAO_EMBLEMA = 3, OPCAO_REINICIAR = 4 } OpcaoMenuTesouro;

typedef struct {
    int numero;
    char codigo_qr[MAX_CODIGO_QR];
    char obra_local[MAX_OBRA_LOCAL];
    char pista_seguinte[MAX_PISTA_TEXTO];
} Pista;

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int lerOpcao(void) {
    int valor;
    while (scanf("%d", &valor) != 1) {
        limparBuffer();
        printf("Entrada invalida. Introduza um numero: ");
    }
    limparBuffer();
    return valor;
}

void guardarProgresso(int perfil, int progresso, int emblema) {
    FILE *f = fopen(FICHEIRO_PROGRESSO, "w");
    if (f) {
        fprintf(f, "%d %d %d\n", perfil, progresso, emblema);
        fclose(f);
    }
}

void carregarProgresso(int *perfil, int *progresso, int *emblema) {
    *perfil = *progresso = *emblema = 0;
    FILE *f = fopen(FICHEIRO_PROGRESSO, "r");
    if (f) {
        if (fscanf(f, "%d %d %d", perfil, progresso, emblema) != 3) *perfil = *progresso = *emblema = 0;
        if (*progresso < 0) *progresso = 0;
        if (*progresso > TOTAL_PISTAS) *progresso = TOTAL_PISTAS;
        fclose(f);
    }
}

void mostrarEmblema(void) {
    printf("\n**************************************************\n"
           "*        PARABENS! CACA AO TESOURO CONCLUIDA     *\n"
           "*        [ EMBLEMA VIRTUAL CONQUISTADO ]         *\n"
           "*         >> Explorador Mestre do MNSR <<        *\n"
           "*  (Sessao 100%% anonima - conformidade RGPD)     *\n"
           "**************************************************\n");
}

static int iniciarSessao(int *perfil, int *progresso, int *emblema) {
    if (*perfil == ESTADO_ATIVO) {
        printf("\n[Sessao Anonima Recuperada] Progresso: %d/%d\n", *progresso, TOTAL_PISTAS);
        return ESTADO_ATIVO;
    }
    printf("\nBem-vindo a Caca ao Tesouro (Modo 100%% Anonimo/RGPD)!\n1 - Comecar\n0 - Voltar\nOpcao: ");
    if (lerOpcao() != ACAO_CONFIRMAR) return ESTADO_INATIVO;
    *perfil = ESTADO_ATIVO;
    guardarProgresso(*perfil, *progresso, *emblema);
    return ESTADO_ATIVO;
}

static void registarDescoberta(const Pista *p, int perfil, int *progresso, int *emblema, double tempo) {
    printf("\n[QR Code Valido - %.3fs]\nObra: %s\nNova pista: %s\n", tempo, p->obra_local, p->pista_seguinte);
    (*progresso)++;
    if (*progresso >= TOTAL_PISTAS) {
        *emblema = ESTADO_ATIVO;
        mostrarEmblema();
    }
    guardarProgresso(perfil, *progresso, *emblema);
}

void processarQr(const Pista pistas[], int perfil, int *progresso, int *emblema) {
    if (*progresso >= TOTAL_PISTAS) {
        mostrarEmblema();
        return;
    }
    char lido[MAX_ENTRADA_QR];
    printf("Aponte a camara / Introduza o codigo do QR Code: ");
    scanf("%" XSTR(SCANF_LARGURA_QR) "s", lido);
    limparBuffer();
    clock_t inicio = clock();
    if (strcmp(lido, pistas[*progresso].codigo_qr) == 0) {
        registarDescoberta(&pistas[*progresso], perfil, progresso, emblema, (double)(clock() - inicio) / CLOCKS_PER_SEC);
    } else {
        printf("\nQR Code invalido. Progresso mantido: %d/%d\n", *progresso, TOTAL_PISTAS);
    }
}

void iniciarCacaAoTesouro() {
    const Pista pistas[TOTAL_PISTAS] = {
        {1, "MNSR-QR-01", "O Desterro (Soares dos Reis)", "Pista 1: Procura o retrato de Columbano."},
        {2, "MNSR-QR-02", "Retrato de Henrique Pousao", "Pista 2: Sala de Ourivesaria."},
        {3, "MNSR-QR-03", "Custodia de Bemposta", "Pista 3: Escultura Senhora do O."},
        {4, "MNSR-QR-04", "Senhora do O", "Pista 4: Auto-retrato de Aurelia de Sousa."},
        {5, "MNSR-QR-05", "Auto-retrato (Aurelia de Sousa)", "Pista 5: Caixao da Mumia Egipcia."},
        {6, "MNSR-QR-06", "Caixao de Mumia Egipcia", "Pista 6: Biombos japoneses Namban."},
        {7, "MNSR-QR-07", "Biombo Namban", "Pista 7: Busto de Camilo Castelo Branco."},
        {8, "MNSR-QR-08", "Busto de Camilo Castelo Branco", "Fim da Caca ao Tesouro!"}
    };
    int p = 0, prog = 0, emb = 0, camara = ESTADO_ATIVO, opcao = -1;
    carregarProgresso(&p, &prog, &emb);
    if (iniciarSessao(&p, &prog, &emb) == ESTADO_INATIVO) return;

    while (opcao != OPCAO_VOLTAR) {
        printf("\nProgresso: %d/%d | Camara: %s\n1-Ler QR | 2-Camara | 3-Emblema | 4-Reiniciar | 0-Sair\nOpcao: ", prog, TOTAL_PISTAS, camara ? "ON" : "OFF");
        opcao = lerOpcao();
        if (opcao == OPCAO_LER_QR && camara) processarQr(pistas, p, &prog, &emb);
        else if (opcao == OPCAO_CAMARA) camara = !camara;
        else if (opcao == OPCAO_EMBLEMA) { if(emb) mostrarEmblema(); else printf("Progresso: %d/%d\n", prog, TOTAL_PISTAS); }
        else if (opcao == OPCAO_REINICIAR) { prog = 0; emb = ESTADO_INATIVO; guardarProgresso(p, prog, emb); }
    }
}
#endif
