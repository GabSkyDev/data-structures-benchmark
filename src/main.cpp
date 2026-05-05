// =====================================================================
//  main.cpp — Ponto de entrada
//  Coordena: benchmark de ordenação + benchmark de busca + exportação
// =====================================================================

#include "runner.hpp"
#include "busca.hpp"
#include "geracao.hpp"
#include "relatorio.hpp"
#include "config.hpp"

#include <iostream>
#include <algorithm>
#include <random>

int main() {

    // ── Parte 2/3/4: Benchmark de ordenação ──────────────────────────
    std::vector<Linha> resultados = executarBenchmark();

    // ── Parte 2/3: Benchmark de busca ────────────────────────────────
    {
        const size_t N_BUSCA = 100'000;
        std::vector<int> base     = gerarVetor(N_BUSCA, Cenario::ALEATORIO);
        std::vector<int> ordenado = base;
        std::sort(ordenado.begin(), ordenado.end());

        // Alvo reprodutível (seed diferente da geração do vetor)
        std::mt19937 rAlvo(SEED + 1);
        std::uniform_int_distribution<int> dAlvo(0, 1'000'000);
        int alvo = dAlvo(rAlvo);

        auto rSeq     = buscaSequencial  (base,     alvo);
        auto rBin     = buscaBinaria     (ordenado, alvo);
        auto rBinInst = buscaBinariaInstr(ordenado, alvo);

        imprimirBusca(alvo, rSeq, rBin, rBinInst);
    }

    // ── Parte 4: Exportar CSV para gráficos ──────────────────────────
    salvarCSV(resultados, "resultados_benchmark.csv");

    // ── Encerramento ──────────────────────────────────────────────────
    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Benchmark concluído.                                    ║\n";
    std::cout << "║  Arquivo gerado: resultados_benchmark.csv                ║\n";
    std::cout << "║  Use o CSV para gerar os gráficos do relatório (Parte 4) ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n\n";

    return 0;
}