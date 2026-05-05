#pragma once
// =====================================================================
//  runner.hpp — Orquestrador do benchmark
//  Responsável por: executar 30 repetições por configuração,
//  coletar métricas, calcular estatísticas e devolver os resultados
// =====================================================================

#include "metricas.hpp"
#include "ordenacao.hpp"
#include "geracao.hpp"
#include <vector>

// Retorna true se o algoritmo deve ser pulado para este n/tempo
bool devePular(const AlgInfo& alg, size_t n, long long ultimoTempoNs);

// Executa todas as configurações (cenários × tamanhos × algoritmos)
// e retorna a tabela completa de resultados
std::vector<Linha> executarBenchmark();