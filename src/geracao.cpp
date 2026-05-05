// =====================================================================
//  geracao.cpp — Parte 1: Geração de vetores de dados
// =====================================================================

#include "geracao.hpp"
#include "config.hpp"

#include <algorithm>
#include <numeric>
#include <random>

std::string nomeCenario(Cenario c) {
    switch (c) {
        case Cenario::ALEATORIO:      return "Aleatorio";
        case Cenario::ORDENADO:       return "Ordenado";
        case Cenario::REVERSO:        return "Reverso";
        case Cenario::PARCIAL:        return "Parcial80";
        case Cenario::ALTA_REPETICAO: return "AltaRepet";
        case Cenario::GAUSSIANO:      return "Gaussiano";
    }
    return "Desconhecido";
}

std::vector<int> gerarVetor(size_t n, Cenario c) {
    std::mt19937 rng(SEED);   // seed fixa → reprodutibilidade garantida
    std::vector<int> v(n);

    switch (c) {

    // Distribuição uniforme [0, 1.000.000]
    case Cenario::ALEATORIO: {
        std::uniform_int_distribution<int> dist(0, 1'000'000);
        for (auto& x : v) x = dist(rng);
        break;
    }

    // Vetor já ordenado crescente
    case Cenario::ORDENADO:
        std::iota(v.begin(), v.end(), 0);
        break;

    // Vetor em ordem decrescente
    case Cenario::REVERSO:
        std::iota(v.begin(), v.end(), 0);
        std::reverse(v.begin(), v.end());
        break;

    // 80% ordenado: começa ordenado, depois 20% das posições recebem
    // valores aleatórios, criando "ruído" localizado
    case Cenario::PARCIAL: {
        std::iota(v.begin(), v.end(), 0);
        size_t desordenados = n / 5;   // 20% → 80% ordenado
        std::uniform_int_distribution<int> idx(0, (int)n - 1);
        std::uniform_int_distribution<int> val(0, 1'000'000);
        for (size_t i = 0; i < desordenados; ++i)
            v[idx(rng)] = val(rng);
        break;
    }

    // Alta repetição: valores entre 0 e 100
    case Cenario::ALTA_REPETICAO: {
        std::uniform_int_distribution<int> dist(0, 100);
        for (auto& x : v) x = dist(rng);
        break;
    }

    // Distribuição gaussiana simulada (µ=500.000, σ=100.000), truncada em [0, 1.000.000]
    case Cenario::GAUSSIANO: {
        std::normal_distribution<double> dist(500'000.0, 100'000.0);
        for (auto& x : v)
            x = std::max(0, std::min(1'000'000, (int)dist(rng)));
        break;
    }

    }
    return v;
}