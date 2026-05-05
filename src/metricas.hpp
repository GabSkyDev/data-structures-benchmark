#pragma once
// =====================================================================
//  metricas.hpp — Estruturas de instrumentação e análise estatística
//  Cobre: Parte 3 (Instrumentação) e Parte 4 (Análise Estatística)
// =====================================================================

#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <string>

// ─────────────────────────────────────────────────────────────────────
//  PARTE 3 — Métricas coletadas por execução de algoritmo
// ─────────────────────────────────────────────────────────────────────
struct Metricas {
    long long comparacoes  = 0;   // número de comparações
    long long trocas       = 0;   // número de trocas / movimentações
    long long acessos      = 0;   // leituras + escritas no vetor
    int       profRecursao = 0;   // profundidade máxima de recursão
    long long tempoNs      = 0;   // tempo de execução (nanossegundos)
    long long memoriaBytes = 0;   // memória auxiliar estimada (bytes)
};

// ─────────────────────────────────────────────────────────────────────
//  PARTE 4 — Estatísticas calculadas sobre as 30 repetições
// ─────────────────────────────────────────────────────────────────────
struct Estatisticas {
    double media;
    double desvioPadrao;
    double minimo;
    double maximo;
    double mediana;
    double cv;        // coeficiente de variação (%)
    double ic95inf;   // intervalo de confiança 95% — limite inferior
    double ic95sup;   // intervalo de confiança 95% — limite superior
};

// Recebe vetor de amostras (será ordenado internamente)
// t ≈ 2.045 para n=30, IC 95%
inline Estatisticas calcularEstatisticas(std::vector<double>& vals) {
    size_t n = vals.size();
    std::sort(vals.begin(), vals.end());

    double soma  = std::accumulate(vals.begin(), vals.end(), 0.0);
    double media = soma / (double)n;

    double var = 0.0;
    for (double v : vals) var += (v - media) * (v - media);
    var /= (double)n;
    double dp = std::sqrt(var);

    double mediana = (n % 2 == 0)
        ? (vals[n/2 - 1] + vals[n/2]) / 2.0
        : vals[n/2];

    double cv     = (media != 0.0) ? (dp / media) * 100.0 : 0.0;
    double margem = 2.045 * dp / std::sqrt((double)n);

    return { media, dp, vals.front(), vals.back(),
             mediana, cv, media - margem, media + margem };
}

// ─────────────────────────────────────────────────────────────────────
//  Linha de resultado consolidada (usada pelo CSV e pelo relatório)
// ─────────────────────────────────────────────────────────────────────
struct Linha {
    std::string  algoritmo;
    std::string  cenario;
    size_t       tamanho;
    Estatisticas tempo;
    Estatisticas comparacoes;
    Estatisticas trocas;
    Estatisticas acessos;
    double       profMedia;
    double       memoriaMedia;
};