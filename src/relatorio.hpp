#pragma once
// =====================================================================
//  relatorio.hpp — Saída formatada no terminal e exportação CSV
//  Suporta: Parte 4 (tabelas estatísticas) e Parte 6 (dados do relatório)
// =====================================================================

#include "metricas.hpp"
#include "busca.hpp"
#include <vector>
#include <string>

// Formata número com pontos de milhar  ex.: 1.000.000
std::string fmtN(size_t n);

// Formata tempo em ns → ms ou s
std::string fmtMs(long long ns);

// Imprime cabeçalho do benchmark no terminal
void imprimirCabecalho();

// Imprime uma linha de resultado no terminal (tempo + CV)
void imprimirLinha(const std::string& nomeAlg, long long tempoNs, double cv);

// Imprime resultados dos algoritmos de busca
void imprimirBusca(int alvo,
                   const ResultBusca& seq,
                   const ResultBusca& bin,
                   const ResultBusca& binInstr);

// Salva todos os resultados em CSV para geração de gráficos (Parte 4)
void salvarCSV(const std::vector<Linha>& linhas, const std::string& arquivo);