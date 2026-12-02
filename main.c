/* Rede de Proteção - apoio contra assédio e violência contra a mulher (versão em C)
 * Compilar: gcc -std=c99 -Wall -o rede_protecao main.c
 * Privacidade: o programa NÃO grava nada em disco e NÃO pede dados pessoais. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dados.h"

#ifdef _WIN32
#include <windows.h>
#endif

/* ---------- utilidades ---------- */
static void limparTela(void) {
    int i;
    printf("\033[2J\033[H");               /* terminais modernos */
    for (i = 0; i < 60; i++) putchar('\n'); /* reforço para terminais antigos */
    fflush(stdout);
}

static void linha(void) {
    int i;
    for (i = 0; i < 60; i++) putchar('-');
    putchar('\n');
}

static void titulo(const char *t) {
    limparTela();
    linha();
    printf("  REDE DE PROTEÇÃO  |  %s\n", t);
    linha();
    printf("  (Digite S a qualquer momento para sair rapidamente)\n\n");
}

static void saidaRapida(void) {
    limparTela();
    printf("Programa encerrado.\n");
    exit(0);
}

/* Lê uma linha sem espaços; se for "S" ou "s", executa a saída rápida. */
static void lerLinha(char *dest, size_t tam) {
    char buf[128];
    size_t i, j = 0;
    if (fgets(buf, sizeof(buf), stdin) == NULL) saidaRapida();
    for (i = 0; buf[i] != '\0' && j + 1 < tam; i++)
        if (!isspace((unsigned char)buf[i])) dest[j++] = buf[i];
    dest[j] = '\0';
    if (strcmp(dest, "S") == 0 || strcmp(dest, "s") == 0) saidaRapida();
}

static void pausar(void) {
    char r[16];
    printf("\nPressione ENTER para voltar ao menu...");
    lerLinha(r, sizeof(r));
}

static int lerSimNao(const char *pergunta) {
    char r[16];
    while (1) {
        printf("%s (1 = sim, 2 = não): ", pergunta);
        lerLinha(r, sizeof(r));
        if (strcmp(r, "1") == 0) return 1;
        if (strcmp(r, "2") == 0) return 0;
        printf("  Opção inválida. Digite 1 ou 2.\n");
    }
}

/* ---------- funcionalidades ---------- */
static void tiposDeViolencia(void) {
    int i;
    titulo("Tipos de violência");
    for (i = 0; i < N_TIPOS; i++)
        printf(" * %s: %s\n\n", TIPOS[i].nome, TIPOS[i].descricao);
    printf("A violência não é só física. Reconhecer é o primeiro passo.\n");
    pausar();
}

static void sinaisDeAlerta(void) {
    int i, total = 0, grave = 0;
    titulo("Sinais de alerta (autoavaliação)");
    printf("Responda pensando na sua situação. Nada é salvo.\n\n");
    for (i = 0; i < N_PERGUNTAS; i++) {
        if (lerSimNao(PERGUNTAS[i].texto)) {
            total++;
            if (PERGUNTAS[i].grave) grave = 1;
        }
    }
    printf("\n");
    linha();
    if (grave) {
        printf("ATENÇÃO: há sinais de RISCO ELEVADO.\n"
               "Procure ajuda o quanto antes: ligue 180 (orientação) ou 190 (emergência).\n"
               "Se houver perigo imediato, ligue 190 agora.\n");
    } else if (total >= 3) {
        printf("Há vários sinais de alerta. Isso pode indicar uma relação abusiva.\n"
               "Converse com alguém de confiança e ligue 180 para orientação.\n");
    } else if (total >= 1) {
        printf("Há sinais que merecem atenção. Observe se eles aumentam e\n"
               "não hesite em pedir orientação ao 180.\n");
    } else {
        printf("Nenhum sinal identificado nesta autoavaliação.\n"
               "Se algo ainda a incomoda, confie na sua percepção e peça orientação.\n");
    }
    linha();
    printf("Este questionário NÃO é um diagnóstico nem substitui atendimento profissional.\n");
    pausar();
}

static void planoDeSeguranca(void) {
    int i, faltam = 0, n;
    int feito[N_CHECKLIST];
    titulo("Plano de segurança");
    printf("Marque o que você JÁ fez. Depois mostro o que falta.\n\n");
    for (i = 0; i < N_CHECKLIST; i++) {
        feito[i] = lerSimNao(CHECKLIST[i]);
        if (!feito[i]) faltam++;
    }
    printf("\n");
    linha();
    if (faltam == 0) {
        printf("Parabéns, seu plano está completo. Revise-o de tempos em tempos.\n");
    } else {
        printf("O que ainda falta (%d):\n", faltam);
        n = 1;
        for (i = 0; i < N_CHECKLIST; i++)
            if (!feito[i]) printf("  %d. %s\n", n++, CHECKLIST[i]);
    }
    linha();
    pausar();
}

static void direitos(void) {
    titulo("Seus direitos");
    printf(" * Lei Maria da Penha (Lei 11.340/2006): protege a mulher contra violência\n"
           "   doméstica e familiar (física, psicológica, sexual, patrimonial e moral).\n\n"
           " * Medidas protetivas de urgência: podem ser pedidas na delegacia e\n"
           "   determinadas pela Justiça, como o afastamento do agressor.\n\n"
           " * Feminicídio (Lei 13.104/2015) e importunação sexual (Lei 13.718/2018)\n"
           "   são crimes previstos no Código Penal.\n\n"
           " * Você pode buscar delegacia (inclusive a especializada), Defensoria Pública,\n"
           "   CRAS/CREAS e serviços de saúde. O atendimento deve ser respeitoso.\n\n"
           "Confirme sempre as informações em fontes oficiais, pois leis e serviços mudam.\n");
    pausar();
}

static void redeDeApoio(void) {
    int i;
    titulo("Rede de apoio");
    for (i = 0; i < N_CONTATOS; i++)
        printf("  [%s]  %s\n         %s\n\n", CONTATOS[i].numero, CONTATOS[i].nome, CONTATOS[i].descricao);
    printf("Em perigo imediato, ligue 190.\n"
           "Dica: apague o histórico de chamadas se estiver em risco de ser vigiada.\n");
    pausar();
}

static void sobre(void) {
    titulo("Sobre o sistema");
    printf("Rede de Proteção é um protótipo acadêmico (PRD - Tema 03).\n"
           "Objetivo: facilitar o acesso a informações confiáveis e recursos de apoio,\n"
           "com foco em segurança e privacidade.\n\n"
           "Privacidade: este programa não grava arquivos, não pede nome nem endereço\n"
           "e limpa a tela ao sair.\n");
    pausar();
}

/* ---------- programa principal ---------- */
int main(void) {
    char op[16];
#ifdef _WIN32
    HANDLE h;
    DWORD modo = 0;
    SetConsoleOutputCP(CP_UTF8);
    h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleMode(h, &modo)) SetConsoleMode(h, modo | 0x0004); /* ativa códigos ANSI */
#endif
    while (1) {
        titulo("Menu principal");
        printf("  1 - Tipos de violência\n"
               "  2 - Sinais de alerta (autoavaliação)\n"
               "  3 - Plano de segurança\n"
               "  4 - Meus direitos\n"
               "  5 - Rede de apoio (telefones)\n"
               "  6 - Sobre o sistema\n"
               "  0 - Sair\n\n"
               "Escolha uma opção: ");
        lerLinha(op, sizeof(op));
        if (strcmp(op, "1") == 0) tiposDeViolencia();
        else if (strcmp(op, "2") == 0) sinaisDeAlerta();
        else if (strcmp(op, "3") == 0) planoDeSeguranca();
        else if (strcmp(op, "4") == 0) direitos();
        else if (strcmp(op, "5") == 0) redeDeApoio();
        else if (strcmp(op, "6") == 0) sobre();
        else if (strcmp(op, "0") == 0) saidaRapida();
    }
    return 0;
}
