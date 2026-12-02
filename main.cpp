// Rede de Proteção - apoio contra assédio e violência contra a mulher
// Compilar: g++ -std=c++17 -o rede_protecao main.cpp
// Privacidade: o programa NÃO grava nada em disco e NÃO pede dados pessoais.
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

#include "dados.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ---------- utilidades ----------
void limparTela() {
    cout << "\033[2J\033[H";                 // terminais modernos
    cout << string(60, '\n') << flush;       // reforço para terminais antigos
}

void linha() { cout << string(60, '-') << "\n"; }

void titulo(const string& t) {
    limparTela();
    linha();
    cout << "  REDE DE PROTEÇÃO  |  " << t << "\n";
    linha();
    cout << "  (Digite S a qualquer momento para sair rapidamente)\n\n";
}

void saidaRapida() {
    limparTela();
    cout << "Programa encerrado.\n";
    exit(0);
}

// Lê uma linha; se for "S"/"s", executa a saída rápida.
string lerLinha() {
    string s;
    getline(cin, s);
    if (!cin) saidaRapida();
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c) { return isspace(c); }), s.end());
    if (s == "S" || s == "s") saidaRapida();
    return s;
}

void pausar() {
    cout << "\nPressione ENTER para voltar ao menu...";
    lerLinha();
}

bool lerSimNao(const string& pergunta) {
    while (true) {
        cout << pergunta << " (1 = sim, 2 = não): ";
        string r = lerLinha();
        if (r == "1") return true;
        if (r == "2") return false;
        cout << "  Opção inválida. Digite 1 ou 2.\n";
    }
}

// ---------- funcionalidades ----------
void tiposDeViolencia() {
    titulo("Tipos de violência");
    for (const auto& t : TIPOS)
        cout << " * " << t.nome << ": " << t.descricao << "\n\n";
    cout << "A violência não é só física. Reconhecer é o primeiro passo.\n";
    pausar();
}

void sinaisDeAlerta() {
    titulo("Sinais de alerta (autoavaliação)");
    cout << "Responda pensando na sua situação. Nada é salvo.\n\n";
    int total = 0;
    bool grave = false;
    for (const auto& p : PERGUNTAS) {
        if (lerSimNao(p.texto)) {
            total++;
            if (p.grave) grave = true;
        }
    }
    cout << "\n";
    linha();
    if (grave) {
        cout << "ATENÇÃO: há sinais de RISCO ELEVADO.\n"
             << "Procure ajuda o quanto antes: ligue 180 (orientação) ou 190 (emergência).\n"
             << "Se houver perigo imediato, ligue 190 agora.\n";
    } else if (total >= 3) {
        cout << "Há vários sinais de alerta. Isso pode indicar uma relação abusiva.\n"
             << "Converse com alguém de confiança e ligue 180 para orientação.\n";
    } else if (total >= 1) {
        cout << "Há sinais que merecem atenção. Observe se eles aumentam e\n"
             << "não hesite em pedir orientação ao 180.\n";
    } else {
        cout << "Nenhum sinal identificado nesta autoavaliação.\n"
             << "Se algo ainda a incomoda, confie na sua percepção e peça orientação.\n";
    }
    linha();
    cout << "Este questionário NÃO é um diagnóstico nem substitui atendimento profissional.\n";
    pausar();
}

void planoDeSeguranca() {
    titulo("Plano de segurança");
    cout << "Marque o que você JÁ fez. Depois mostro o que falta.\n\n";
    vector<string> faltando;
    for (const auto& item : CHECKLIST) {
        if (!lerSimNao(item)) faltando.push_back(item);
    }
    cout << "\n";
    linha();
    if (faltando.empty()) {
        cout << "Parabéns, seu plano está completo. Revise-o de tempos em tempos.\n";
    } else {
        cout << "O que ainda falta (" << faltando.size() << "):\n";
        for (size_t i = 0; i < faltando.size(); i++)
            cout << "  " << i + 1 << ". " << faltando[i] << "\n";
    }
    linha();
    pausar();
}

void direitos() {
    titulo("Seus direitos");
    cout << " * Lei Maria da Penha (Lei 11.340/2006): protege a mulher contra violência\n"
         << "   doméstica e familiar (física, psicológica, sexual, patrimonial e moral).\n\n"
         << " * Medidas protetivas de urgência: podem ser pedidas na delegacia e\n"
         << "   determinadas pela Justiça, como o afastamento do agressor.\n\n"
         << " * Feminicídio (Lei 13.104/2015) e importunação sexual (Lei 13.718/2018)\n"
         << "   são crimes previstos no Código Penal.\n\n"
         << " * Você pode buscar delegacia (inclusive a especializada), Defensoria Pública,\n"
         << "   CRAS/CREAS e serviços de saúde. O atendimento deve ser respeitoso.\n\n"
         << "Confirme sempre as informações em fontes oficiais, pois leis e serviços mudam.\n";
    pausar();
}

void redeDeApoio() {
    titulo("Rede de apoio");
    for (const auto& c : CONTATOS) {
        cout << "  [" << c.numero << "]  " << c.nome << "\n"
             << "         " << c.descricao << "\n\n";
    }
    cout << "Em perigo imediato, ligue 190.\n"
         << "Dica: apague o histórico de chamadas se estiver em risco de ser vigiada.\n";
    pausar();
}

void sobre() {
    titulo("Sobre o sistema");
    cout << "Rede de Proteção é um protótipo acadêmico (PRD - Tema 03).\n"
         << "Objetivo: facilitar o acesso a informações confiáveis e recursos de apoio,\n"
         << "com foco em segurança e privacidade.\n\n"
         << "Privacidade: este programa não grava arquivos, não pede nome nem endereço\n"
         << "e limpa a tela ao sair.\n";
    pausar();
}

// ---------- programa principal ----------
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (GetConsoleMode(h, &modo)) SetConsoleMode(h, modo | 0x0004);  // ativa códigos ANSI
#endif
    while (true) {
        titulo("Menu principal");
        cout << "  1 - Tipos de violência\n"
             << "  2 - Sinais de alerta (autoavaliação)\n"
             << "  3 - Plano de segurança\n"
             << "  4 - Meus direitos\n"
             << "  5 - Rede de apoio (telefones)\n"
             << "  6 - Sobre o sistema\n"
             << "  0 - Sair\n\n"
             << "Escolha uma opção: ";
        string op = lerLinha();
        if (op == "1") tiposDeViolencia();
        else if (op == "2") sinaisDeAlerta();
        else if (op == "3") planoDeSeguranca();
        else if (op == "4") direitos();
        else if (op == "5") redeDeApoio();
        else if (op == "6") sobre();
        else if (op == "0") saidaRapida();
    }
}
