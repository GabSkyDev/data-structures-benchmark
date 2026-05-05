#pragma once
// =====================================================================
//  ordenacao.hpp — Parte 2: Algoritmos de ordenação
//                  Parte 3: Instrumentação embutida em cada algoritmo
// =====================================================================

#include "metricas.hpp"
#include <vector>
#include <functional>
#include <string>

// ─────────────────────────────────────────────────────────────────────
//  Algoritmos obrigatórios — O(n²)
// ─────────────────────────────────────────────────────────────────────
void bubbleSort    (std::vector<int>& v, Metricas& m);
void insertionSort (std::vector<int>& v, Metricas& m);
void selectionSort (std::vector<int>& v, Metricas& m);

// ─────────────────────────────────────────────────────────────────────
//  Algoritmos obrigatórios — O(n log n)
// ─────────────────────────────────────────────────────────────────────
void mergeSort     (std::vector<int>& v, Metricas& m);
void quickSort     (std::vector<int>& v, Metricas& m);   // pivô simples
void quickSortRand (std::vector<int>& v, Metricas& m);   // pivô aleatório
void heapSort      (std::vector<int>& v, Metricas& m);
void shellSort     (std::vector<int>& v, Metricas& m);

// ─────────────────────────────────────────────────────────────────────
//  Comparação com biblioteca padrão (critério de avaliação extra)
// ─────────────────────────────────────────────────────────────────────
void stdSort       (std::vector<int>& v, Metricas& m);   // introsort
void stdStableSort (std::vector<int>& v, Metricas& m);   // timsort

// ─────────────────────────────────────────────────────────────────────
//  Descritor usado pelo runner para iterar sobre os algoritmos
// ─────────────────────────────────────────────────────────────────────
struct AlgInfo {
    std::string nome;
    std::function<void(std::vector<int>&, Metricas&)> func;
    bool lento;   // true = O(n²), será pulado em vetores grandes
};

// Retorna a lista completa de algoritmos configurados
std::vector<AlgInfo> listarAlgoritmos();