#pragma once
// =====================================================================
//  busca.hpp — Parte 2: Algoritmos de busca
//              Parte 3: Instrumentação (comparações + acessos + tempo)
// =====================================================================

#include <vector>

// ─────────────────────────────────────────────────────────────────────
//  Resultado de uma operação de busca
// ─────────────────────────────────────────────────────────────────────
struct ResultBusca {
    long long comparacoes = 0;
    long long acessos     = 0;
    int       indice      = -1;   // -1 se não encontrado
    long long tempoNs     = 0;
};

// ─────────────────────────────────────────────────────────────────────
//  Busca Sequencial — O(n)
//  Funciona em qualquer vetor (ordenado ou não)
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaSequencial(const std::vector<int>& v, int alvo);

// ─────────────────────────────────────────────────────────────────────
//  Busca Binária — O(log n)
//  Requer vetor ordenado
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaBinaria(const std::vector<int>& v, int alvo);

// ─────────────────────────────────────────────────────────────────────
//  Busca Binária Instrumentada — O(log n)
//  Igual à busca binária, porém com contagem detalhada de comparações
//  e acessos exibida separadamente no relatório
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaBinariaInstr(const std::vector<int>& v, int alvo);