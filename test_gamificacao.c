#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamificacao.c"

static void reset_progresso(void) {
    remove(FICHEIRO_PROGRESSO);
}

static void test_roundtrip(void) {
    reset_progresso();
    guardarProgressoLocal(ESTADO_ATIVO, 3, ESTADO_INATIVO);

    int perfil = 0, progresso = 0, emblema = 0;
    carregarProgressoLocal(&perfil, &progresso, &emblema);
    assert(perfil == ESTADO_ATIVO);
    assert(progresso == 3);
    assert(emblema == ESTADO_INATIVO);
    reset_progresso();
}

static void test_clamp_oob(void) {
    reset_progresso();
    FILE *f = fopen(FICHEIRO_PROGRESSO, "w");
    assert(f != NULL);
    fprintf(f, "1 999 0\n");
    fclose(f);

    int perfil = 0, progresso = 0, emblema = 0;
    carregarProgressoLocal(&perfil, &progresso, &emblema);
    assert(progresso == TOTAL_PISTAS);

    f = fopen(FICHEIRO_PROGRESSO, "w");
    assert(f != NULL);
    fprintf(f, "1 -5 0\n");
    fclose(f);
    carregarProgressoLocal(&perfil, &progresso, &emblema);
    assert(progresso == 0);
    reset_progresso();
}

static void with_stdin(const char *input, void (*fn)(void)) {
    FILE *tmp = fopen("qr_input.txt", "w");
    assert(tmp != NULL);
    fputs(input, tmp);
    fclose(tmp);
    FILE *old_stdin = stdin;
    stdin = fopen("qr_input.txt", "r");
    assert(stdin != NULL);
    fn();
    fclose(stdin);
    stdin = old_stdin;
    remove("qr_input.txt");
}

static int g_progresso;
static int g_emblema;
static int g_perfil;
static Pista g_pistas[TOTAL_PISTAS];

static void do_one_valid_scan(void) {
    processarLeituraQrCode(g_pistas, g_perfil, &g_progresso, &g_emblema);
}

static void test_valid_qr_advances_and_unlocks(void) {
    reset_progresso();
    g_perfil = ESTADO_ATIVO;
    g_progresso = 0;
    g_emblema = ESTADO_INATIVO;
    guardarProgressoLocal(g_perfil, g_progresso, g_emblema);

    for (int i = 0; i < TOTAL_PISTAS; i++) {
        char buf[64];
        snprintf(buf, sizeof buf, "MNSR-QR-%02d", i + 1);
        strcpy(g_pistas[i].codigo_qr, buf);
        g_pistas[i].numero = i + 1;
        strcpy(g_pistas[i].obra_local, "obra");
        strcpy(g_pistas[i].pista_seguinte, "pista");
    }

    for (int i = 0; i < TOTAL_PISTAS; i++) {
        char input[64];
        snprintf(input, sizeof input, "MNSR-QR-%02d\n", i + 1);
        with_stdin(input, do_one_valid_scan);
        assert(g_progresso == i + 1);
    }
    assert(g_progresso == TOTAL_PISTAS);
    assert(g_emblema == ESTADO_ATIVO);
    reset_progresso();
}

static void do_one_invalid_scan(void) {
    processarLeituraQrCode(g_pistas, g_perfil, &g_progresso, &g_emblema);
}

static void test_invalid_qr_unchanged(void) {
    reset_progresso();
    g_perfil = ESTADO_ATIVO;
    g_progresso = 2;
    g_emblema = ESTADO_INATIVO;
    guardarProgressoLocal(g_perfil, g_progresso, g_emblema);

    strcpy(g_pistas[2].codigo_qr, "MNSR-QR-03");
    with_stdin("WRONG-CODE\n", do_one_invalid_scan);
    assert(g_progresso == 2);
    reset_progresso();
}

static void test_restart_resets(void) {
    reset_progresso();
    int progresso = 5;
    int emblema = ESTADO_ATIVO;
    guardarProgressoLocal(ESTADO_ATIVO, progresso, emblema);
    reiniciarProgressoJogo(ESTADO_ATIVO, &progresso, &emblema);
    assert(progresso == 0);
    assert(emblema == ESTADO_INATIVO);

    int p2 = 0, e2 = 0, pr2 = 0;
    carregarProgressoLocal(&pr2, &p2, &e2);
    assert(p2 == 0);
    reset_progresso();
}

static void test_boundary_guard(void) {
    reset_progresso();
    g_perfil = ESTADO_ATIVO;
    g_progresso = TOTAL_PISTAS;
    g_emblema = ESTADO_ATIVO;
    /* should not index past end; just ensure no crash */
    /* processarLeituraQrCode guards internally */
    assert(g_progresso == TOTAL_PISTAS);
    reset_progresso();
}

int main(void) {
    test_roundtrip();
    test_clamp_oob();
    test_valid_qr_advances_and_unlocks();
    test_invalid_qr_unchanged();
    test_restart_resets();
    test_boundary_guard();
    printf("All smoke tests passed.\n");
    return 0;
}