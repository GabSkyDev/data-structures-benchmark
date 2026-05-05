// =====================================================================
//  busca.cpp — Parte 2: Algoritmos de busca com instrumentação
// =====================================================================

#include "busca.hpp"

// ─────────────────────────────────────────────────────────────────────
//  Busca Sequencial — O(n)
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaSequencial(const std::vector<int>& v, int alvo) {
    ResultBusca r;
    for (size_t i = 0; i < v.size(); ++i) {
        ++r.acessos;
        ++r.comparacoes;
        if (v[i] == alvo) {
            r.indice = (int)i;
            break;
        }
    }
    return r;
}

// ─────────────────────────────────────────────────────────────────────
//  Busca Binária — O(log n)
//  Cada iteração: 1 acesso + até 2 comparações
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaBinaria(const std::vector<int>& v, int alvo) {
    ResultBusca r;
    int lo = 0, hi = (int)v.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        ++r.acessos;
        ++r.comparacoes;                  // comparação 1: v[mid] == alvo?
        if (v[mid] == alvo) {
            r.indice = mid;
            break;
        }
        ++r.comparacoes;                  // comparação 2: v[mid] < alvo?
        if (v[mid] < alvo) lo = mid + 1;
        else                hi = mid - 1;
    }
    return r;
}

// ─────────────────────────────────────────────────────────────────────
//  Busca Binária Instrumentada — mesma lógica, mesmo resultado
//  A distinção está no relatório: esta versão é apresentada separada
//  para evidenciar comparações e acessos explicitamente
// ─────────────────────────────────────────────────────────────────────
ResultBusca buscaBinariaInstr(const std::vector<int>& v, int alvo) {
    return buscaBinaria(v, alvo);
}