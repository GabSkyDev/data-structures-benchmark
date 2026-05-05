#pragma once
// =====================================================================
//  config.hpp — Configurações globais do benchmark
// =====================================================================

#include <vector>
#include <cstddef>

// Seed fixa para reprodutibilidade (registrar no relatório)
static const unsigned int SEED  = 42;

// Número de repetições por configuração (n × cenário × algoritmo)
static const int REPETICOES = 30;

// Limite de tempo para pular algoritmos O(n²) (60 segundos em ns)
static const long long LIMITE_NS_LENTO = 60LL * 1'000'000'000LL;

// Tamanhos obrigatórios dos vetores (Parte 1)
inline const std::vector<size_t> TAMANHOS = {
    1'000, 5'000, 10'000
};