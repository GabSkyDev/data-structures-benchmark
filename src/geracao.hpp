#pragma once
// =====================================================================
//  geracao.hpp — Parte 1: Geração de vetores de dados
// =====================================================================

#include <vector>
#include <string>
#include <cstddef>

// ─────────────────────────────────────────────────────────────────────
//  Cenários obrigatórios (mínimo 6 — conforme enunciado)
// ─────────────────────────────────────────────────────────────────────
enum class Cenario {
    ALEATORIO,       // distribuição uniforme [0, 1.000.000]
    ORDENADO,        // crescente  0, 1, 2, ..., n-1
    REVERSO,         // decrescente n-1, ..., 1, 0
    PARCIAL,         // 80% ordenado + 20% posições aleatórias
    ALTA_REPETICAO,  // valores entre 0 e 100
    GAUSSIANO        // distribuição normal (µ=500.000, σ=100.000)
};

// Retorna o nome do cenário como string (para exibição e CSV)
std::string nomeCenario(Cenario c);

// Gera um vetor de tamanho n para o cenário c com a seed configurada
std::vector<int> gerarVetor(size_t n, Cenario c);