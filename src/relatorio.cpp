// =====================================================================
//  relatorio.cpp — Saída no terminal e exportação CSV
// =====================================================================

#include "relatorio.hpp"
#include "config.hpp"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// ─────────────────────────────────────────────────────────────────────
//  Utilitários de formatação
// ─────────────────────────────────────────────────────────────────────
std::string fmtN(size_t n) {
    std::string s = std::to_string(n);
    int p = (int)s.size() - 3;
    while (p > 0) { s.insert(p, "."); p -= 3; }
    return s;
}

std::string fmtMs(long long ns) {
    if (ns < 0) return "     —    ";
    double ms = (double)ns / 1e6;
    std::ostringstream o;
    if (ms < 1000.0)
        o << std::fixed << std::setprecision(2) << ms << " ms";
    else
        o << std::fixed << std::setprecision(2) << ms / 1000.0 << " s ";
    return o.str();
}

// ─────────────────────────────────────────────────────────────────────
//  Terminal
// ─────────────────────────────────────────────────────────────────────
void imprimirCabecalho() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  BENCHMARK EXPERIMENTAL – ESTRUTURAS DE DADOS / 2026        ║\n";
    std::cout << "║  Prof. Israel Florentino – Fac. Engenheiro Salvador Arena    ║\n";
    std::cout << "║  Seed=" << SEED
              << "  Repeticoes=" << REPETICOES
              << "                                   ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n\n";
}

void imprimirLinha(const std::string& nomeAlg, long long tempoNs, double cv) {
    std::cout << " " << std::setw(15) << std::left << nomeAlg << ": "
              << std::setw(11) << fmtMs(tempoNs)
              << " (CV=" << std::fixed << std::setprecision(1) << cv << "%) │";
}

void imprimirBusca(int alvo,
                   const ResultBusca& seq,
                   const ResultBusca& bin,
                   const ResultBusca& binInstr) {
    std::cout << "\n══════ BUSCA (n=100.000, cenário aleatório) ══════\n";
    std::cout << "  Alvo buscado: " << alvo << "\n";
    std::cout << "  Busca Sequencial        – comparações: " << seq.comparacoes
              << " | acessos: " << seq.acessos
              << " | índice: " << seq.indice << "\n";
    std::cout << "  Busca Binária           – comparações: " << bin.comparacoes
              << " | acessos: " << bin.acessos
              << " | índice: " << bin.indice << "\n";
    std::cout << "  Busca Binária (instr.)  – comparações: " << binInstr.comparacoes
              << " | acessos: " << binInstr.acessos << "\n\n";
}

// ─────────────────────────────────────────────────────────────────────
//  CSV — Parte 4: dados para gráficos e análise estatística
// ─────────────────────────────────────────────────────────────────────
void salvarCSV(const std::vector<Linha>& linhas, const std::string& arquivo) {
    std::ofstream f(arquivo);

    // Cabeçalho
    f << "Algoritmo,Cenario,Tamanho,"
      << "Tempo_Media_ns,Tempo_DP,Tempo_Min,Tempo_Max,"
      << "Tempo_Mediana,Tempo_CV,Tempo_IC95inf,Tempo_IC95sup,"
      << "Comp_Media,Comp_DP,Comp_Min,Comp_Max,"
      << "Trocas_Media,Acessos_Media,"
      << "ProfRecursao_Media,Memoria_Media_bytes\n";

    for (const auto& l : linhas) {
        f << l.algoritmo        << ","
          << l.cenario          << ","
          << l.tamanho          << ","
          // Tempo
          << l.tempo.media         << ","
          << l.tempo.desvioPadrao  << ","
          << l.tempo.minimo        << ","
          << l.tempo.maximo        << ","
          << l.tempo.mediana       << ","
          << l.tempo.cv            << ","
          << l.tempo.ic95inf       << ","
          << l.tempo.ic95sup       << ","
          // Comparações
          << l.comparacoes.media        << ","
          << l.comparacoes.desvioPadrao << ","
          << l.comparacoes.minimo       << ","
          << l.comparacoes.maximo       << ","
          // Trocas / Acessos
          << l.trocas.media   << ","
          << l.acessos.media  << ","
          // Recursão / Memória
          << l.profMedia      << ","
          << l.memoriaMedia   << "\n";
    }

    std::cout << "\n  → CSV salvo em: " << arquivo << "\n";
}