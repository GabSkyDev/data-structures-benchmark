// =====================================================================
//  runner.cpp — Orquestrador do benchmark
//  Parte 3: 30 repetições por configuração (n × cenário × algoritmo)
//  Parte 4: coleta e agrega estatísticas por configuração
// =====================================================================

#include "runner.hpp"
#include "config.hpp"
#include "relatorio.hpp"

#include <iostream>
#include <iomanip>
#include <chrono>

// ─────────────────────────────────────────────────────────────────────
//  Medir tempo de uma função em nanossegundos
// ─────────────────────────────────────────────────────────────────────
template<typename Func>
static long long medirNs(Func&& f) {
    auto ini = std::chrono::high_resolution_clock::now();
    f();
    auto fim = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(fim - ini).count();
}

// ─────────────────────────────────────────────────────────────────────
//  Decide se deve pular um algoritmo lento para este tamanho
// ─────────────────────────────────────────────────────────────────────
bool devePular(const AlgInfo& alg, size_t n, long long ultimoTempoNs) {
    if (!alg.lento) return false;
    if (ultimoTempoNs > LIMITE_NS_LENTO) return true;
    if (n > 100'000) return true;
    return false;
}

// ─────────────────────────────────────────────────────────────────────
//  Loop principal do benchmark
// ─────────────────────────────────────────────────────────────────────
std::vector<Linha> executarBenchmark() {
    imprimirCabecalho();

    auto algoritmos = listarAlgoritmos();

    const std::vector<Cenario> cenarios = {
        Cenario::ALEATORIO,
        Cenario::ORDENADO,
        Cenario::REVERSO,
        Cenario::PARCIAL,
        Cenario::ALTA_REPETICAO,
        Cenario::GAUSSIANO
    };

    std::vector<Linha> resultado;

    for (auto cen : cenarios) {
        std::cout << "══════ CENÁRIO: " << nomeCenario(cen) << " ══════\n";

        // Controla se o algoritmo "lento" já estourou o limite no tamanho anterior
        std::vector<long long> ultimoTempo(algoritmos.size(), 0);

        for (size_t n : TAMANHOS) {
            std::cout << "  n = " << std::setw(9) << fmtN(n) << " │";

            // Gera o vetor base UMA vez (reprodutível pela seed)
            std::vector<int> base = gerarVetor(n, cen);

            for (size_t ai = 0; ai < algoritmos.size(); ++ai) {
                auto& alg = algoritmos[ai];

                if (devePular(alg, n, ultimoTempo[ai])) {
                    std::cout << " " << std::setw(15) << std::left
                              << alg.nome << ":  (pulado)  │";
                    ultimoTempo[ai] = -1;
                    continue;
                }

                // Coleta de amostras — 30 repetições
                std::vector<double> tempos, comps, trocasV, acessosV, profs, mems;

                for (int rep = 0; rep < REPETICOES; ++rep) {
                    std::vector<int> v = base;   // cópia fresca a cada repetição
                    Metricas met;
                    met.tempoNs = medirNs([&]() { alg.func(v, met); });

                    tempos.push_back((double)met.tempoNs);
                    comps.push_back((double)met.comparacoes);
                    trocasV.push_back((double)met.trocas);
                    acessosV.push_back((double)met.acessos);
                    profs.push_back((double)met.profRecursao);
                    mems.push_back((double)met.memoriaBytes);
                }

                ultimoTempo[ai] = (long long)tempos[0];

                // Estatísticas das 30 execuções
                auto eT  = calcularEstatisticas(tempos);
                auto eC  = calcularEstatisticas(comps);
                auto eTr = calcularEstatisticas(trocasV);
                auto eA  = calcularEstatisticas(acessosV);
                auto eP  = calcularEstatisticas(profs);
                auto eM  = calcularEstatisticas(mems);

                resultado.push_back({
                    alg.nome, nomeCenario(cen), n,
                    eT, eC, eTr, eA,
                    eP.media, eM.media
                });

                imprimirLinha(alg.nome, (long long)eT.media, eT.cv);
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    return resultado;
}