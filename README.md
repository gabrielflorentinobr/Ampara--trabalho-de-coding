# Rede de Proteção (Tema 03 — PRD)

Aplicação de console de apoio contra assédio e violência contra a mulher, em **C++** e em **C**.

## Compilar e executar
**C++ (C++17):**

    g++ -std=c++17 -o rede_protecao main.cpp
    ./rede_protecao          # Windows: rede_protecao.exe

**C (C99):**

    cd c
    gcc -std=c99 -o rede_protecao main.c
    ./rede_protecao          # Windows: rede_protecao.exe

## Funcionalidades
1. Tipos de violência  2. Sinais de alerta  3. Plano de segurança
4. Direitos (Lei Maria da Penha)  5. Rede de apoio  6. Sobre

## Privacidade
Não grava arquivos, não pede dados pessoais e limpa a tela ao sair.
Digite **S** em qualquer pergunta para a saída rápida.

## Estrutura
- `main.cpp` e `dados.hpp`: versão em C++
- `c/main.c` e `c/dados.h`: versão em C (mesmas funções e mesmo menu)
