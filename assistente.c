#ifndef ASSISTENTE_H
#define ASSISTENTE_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ID_FICHA 20
#define MAX_TITULO 80
#define MAX_KEYWORDS 120
#define MAX_AUTOR 80
#define MAX_ANO 64
#define MAX_TECNICA 100
#define MAX_SALA 80
#define MAX_CONTEXTO 350
#define MAX_FONTE 120
#define MAX_PERGUNTA 256
#define MAX_RESPOSTA 700

typedef struct {
    char id_ficha[MAX_ID_FICHA];
    char titulo[MAX_TITULO];
    char keywords[MAX_KEYWORDS];
    char autor[MAX_AUTOR];
    char ano[MAX_ANO];
    char tecnica[MAX_TECNICA];
    char sala[MAX_SALA];
    char contexto[MAX_CONTEXTO];
    char fonte[MAX_FONTE];
} FichaObra;

static int ligacao_rede = 1;
static char pergunta_pendente[MAX_PERGUNTA] = "";
static int tem_pergunta_pendente = 0;

static int lerOpcaoAssistente() {
    int valor;
    while (scanf("%d", &valor) != 1) {
        while (getchar() != '\n');
        printf("Entrada invalida. Introduza um numero: ");
    }
    while (getchar() != '\n');
    return valor;
}

static void normalizarTexto(const char *origem, char *destino, int max_len) {
    int j = 0;
    for (int i = 0; origem[i] != '\0' && j < max_len - 1; i++) {
        unsigned char c = (unsigned char)origem[i];
        if (c < 128) {
            if (isalnum(c) || c == ' ') destino[j++] = (char)tolower(c);
            else destino[j++] = ' ';
        } else if (c == 0xC3 && origem[i + 1] != '\0') {
            unsigned char next = (unsigned char)origem[++i];
            if (next >= 0x80 && next <= 0x85) destino[j++] = 'a';
            else if (next >= 0xA0 && next <= 0xA5) destino[j++] = 'a';
            else if (next >= 0x88 && next <= 0x8B) destino[j++] = 'e';
            else if (next >= 0xA8 && next <= 0xAB) destino[j++] = 'e';
            else if (next >= 0x8C && next <= 0x8F) destino[j++] = 'i';
            else if (next >= 0xAC && next <= 0xAF) destino[j++] = 'i';
            else if (next >= 0x92 && next <= 0x96) destino[j++] = 'o';
            else if (next >= 0xB2 && next <= 0xB6) destino[j++] = 'o';
            else if (next >= 0x99 && next <= 0x9C) destino[j++] = 'u';
            else if (next >= 0xB9 && next <= 0xBC) destino[j++] = 'u';
            else if (next == 0x87 || next == 0xA7) destino[j++] = 'c';
        }
    }
    destino[j] = '\0';
}

static int carregarBaseConhecimento(FichaObra acervo[]) {
    const FichaObra dados[] = {
        {"FT-MNSR-001", "O Desterro", "desterro soares dos reis escultura marmore", "Antonio Soares dos Reis", "1872", "Escultura em marmore de Carrara (178 x 72 x 92 cm)", "Sala de Escultura Oitocentista (Piso 1)", "Obra-prima do romantismo e naturalismo portugues, esculpida em Roma durante o pensionato do artista. Representa a figura melancolica do exilado inspirada no poema de Alexandre Herculano.", "Ficha Tecnica Oficial MNSR (Inv. 12 Esc) & Catalogo do Acervo"},
        {"FT-MNSR-002", "Retrato de Henrique Pousao", "retrato de henrique pousao columbano bordalo pinheiro pintura", "Columbano Bordalo Pinheiro", "1881", "Oleo sobre tela (61 x 50 cm)", "Sala de Pintura Naturalista (Piso 1)", "Retrato intimo pintado em Paris quando ambos os artistas eram bolseiros em Franca, destacando o dominio do claro-escuro e da psicologia do retratado.", "Ficha Tecnica Oficial MNSR (Inv. 145 Pint) & Texto Curatorial"},
        {"FT-MNSR-003", "Custodia de Bemposta", "custodia de bemposta ourivesaria ouro pedras preciosas", "Oficina de Ourivesaria Portuguesa (encomenda de D. Joao V)", "1744", "Ouro, prata dourada e pedras preciosas (diamantes, rubis e esmeraldas)", "Sala do Tesouro / Ourivesaria", "Peca emblematica da ourivesaria barroca joanina, originalmente destinada a Capela Real do Palacio da Bemposta em Lisboa.", "Ficha Tecnica Oficial MNSR (Inv. 48 Our) & Guia de Ourivesaria"},
        {"FT-MNSR-004", "Senhora do O", "senhora do o escultura medieval calcario", "Mestre de Pero (oficina de Coimbra)", "Seculo XIV (c. 1330-1340)", "Escultura em pedra calcarea policromada", "Sala de Arte Medieval", "Representacao iconografica da Virgem gravida, caracteristica da escultura gotica portuguesa de influencia coimbra.", "Ficha Tecnica Oficial MNSR (Inv. 89 Esc) & Catalogo Medieval"},
        {"FT-MNSR-005", "Auto-retrato", "auto retrato autoretrato aurelia de sousa pintura", "Aurelia de Sousa", "c. 1900", "Oleo sobre tela (46 x 38 cm)", "Sala de Pintura Moderna / Aurelia de Sousa", "Pintado durante a sua estadia em Paris, este auto-retrato com laco vermelho tornou-se um dos icones da pintura moderna portuguesa.", "Ficha Tecnica Oficial MNSR (Inv. 312 Pint) & Texto Curatorial"},
        {"FT-MNSR-006", "Caixao de Mumia Egipcia", "caixao de mumia egipcia arqueologia egipto", "Oficina Funeraria Egipcia (Periodo Tardio)", "Seculo VII-IV a.C.", "Madeira estucada e policromada", "Sala de Arqueologia / Colecao Egipcia", "Sarcofago antropomorfo decorado com inscricoes hieroglificas e divindades protetoras destinadas a assegurar a vida apos a morte.", "Ficha Tecnica Oficial MNSR (Inv. 19 Arq) & Nucleo de Arqueologia"},
        {"FT-MNSR-007", "Biombo Namban", "biombo namban biombos japoneses artes decorativas", "Escola Kano (Japao, Periodo Momoyama)", "Finais do seculo XVI / inicio do seculo XVII", "Tinta, pigmentos e folha de ouro sobre papel", "Sala de Artes Decorativas / Expansao Portuguesa", "Retrata a chegada da nau do trato portuguesa ao porto de Nagasaki e o encontro cultural entre mercadores portugueses, missionarios e japoneses.", "Ficha Tecnica Oficial MNSR (Inv. 77 AD) & Catalogo Namban"},
        {"FT-MNSR-008", "Busto de Camilo Castelo Branco", "busto de camilo castelo branco bronze", "Antonio Teixeira Lopes", "1891", "Escultura em bronze fundido", "Galeria de Escultura Final de Seculo", "Homenagem escultorica ao celebre romancista portugues, executada logo apos a sua morte com forte expressividade naturalista.", "Ficha Tecnica Oficial MNSR (Inv. 204 Esc) & Arquivo MNSR"}
    };
    for (int i = 0; i < 8; i++) acervo[i] = dados[i];
    return 8;
}

static int pertenceAoDominioMuseu(const char *norm) {
    const char *termos[] = {"museu", "mnsr", "acervo", "obra", "quadro", "pintura", "escultura", "artista", "autor", "sala", "visita", "ourivesaria", "arqueologia", "retrato", "arte"};
    for (size_t i = 0; i < sizeof(termos) / sizeof(termos[0]); i++) {
        if (strstr(norm, termos[i])) return 1;
    }
    return 0;
}

static int encontrarObraNaBase(const char *norm, const FichaObra acervo[], int total) {
    const char *keywords[] = {"desterro", "pousao", "bemposta", "senhora do o", "aurelia", "mumia", "namban", "camilo"};
    for (int i = 0; i < 8; i++) {
        if (strstr(norm, keywords[i])) return i;
    }
    char tit[MAX_TITULO];
    for (int i = 0; i < total; i++) {
        normalizarTexto(acervo[i].titulo, tit, sizeof(tit));
        if (strstr(norm, tit)) return i;
    }
    return -1;
}

static int responder(const char *pergunta, const FichaObra *o, char *out, int max) {
    char norm[MAX_PERGUNTA];
    normalizarTexto(pergunta, norm, sizeof(norm));

    if (strstr(norm, "autor") || strstr(norm, "quem")) {
        snprintf(out, max, "Autor de '%s': %s. Fonte: %s", o->titulo, o->autor, o->fonte);
    } else if (strstr(norm, "ano")) {
        snprintf(out, max, "A obra '%s' data de %s. Fonte: %s", o->titulo, o->ano, o->fonte);
    } else if (strstr(norm, "sala")) {
        snprintf(out, max, "A obra '%s' esta na %s. Fonte: %s", o->titulo, o->sala, o->fonte);
    } else if (strstr(norm, "tecnica")) {
        snprintf(out, max, "Tecnica: %s. Fonte: %s", o->tecnica, o->fonte);
    } else {
        snprintf(out, max, "Obra: %s | Autor: %s | Ano: %s\nTecnica: %s | Sala: %s\nContexto: %s\nFonte: %s", o->titulo, o->autor, o->ano, o->tecnica, o->sala, o->contexto, o->fonte);
    }
    return 1;
}

static void processarEnvio(const char *pergunta, FichaObra acervo[], int total) {
    char resposta[MAX_RESPOSTA];
    int idx = encontrarObraNaBase(pergunta, acervo, total);
    if (idx == -1) {
        snprintf(resposta, sizeof(resposta), "Lamento, apenas respondo sobre obras do MNSR.");
    } else {
        responder(pergunta, &acervo[idx], resposta, sizeof(resposta));
    }
    printf("\n[Assistente] %s\n", resposta);
}

void iniciarAssistenteIA() {
    FichaObra acervo[8];
    int total = carregarBaseConhecimento(acervo);
    int opcao = -1;
    char pergunta[MAX_PERGUNTA];

    printf("\n=== MNSR Digital - Assistente IA ===\n");
    while (opcao != 0) {
        printf("\n1 - Perguntar | 0 - Voltar\nOpcao: ");
        opcao = lerOpcaoAssistente();
        if (opcao == 1) {
            printf("> ");
            fgets(pergunta, sizeof(pergunta), stdin);
            pergunta[strcspn(pergunta, "\r\n")] = '\0';
            processarEnvio(pergunta, acervo, total);
        }
    }
}
#endif
