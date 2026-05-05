// =====================================================================
//  ordenacao.cpp — Parte 2: Algoritmos de ordenação
//                  Parte 3: Instrumentação (comparações, trocas,
//                           acessos, profundidade de recursão, memória)
// =====================================================================

#include "ordenacao.hpp"
#include "config.hpp"

#include <algorithm>
#include <random>

// ─────────────────────────────────────────────────────────────────────
//  BUBBLE SORT  — O(n²)
// ─────────────────────────────────────────────────────────────────────
void bubbleSort(std::vector<int>& v, Metricas& m) {
    size_t n = v.size();
    for (size_t i = 0; i < n - 1; ++i) {
        for (size_t j = 0; j < n - i - 1; ++j) {
            m.acessos += 2;
            ++m.comparacoes;
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                ++m.trocas;
                m.acessos += 2;
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
//  INSERTION SORT  — O(n²) / O(n) melhor caso
// ─────────────────────────────────────────────────────────────────────
void insertionSort(std::vector<int>& v, Metricas& m) {
    size_t n = v.size();
    for (size_t i = 1; i < n; ++i) {
        int chave = v[i];
        ++m.acessos;
        int j = (int)i - 1;
        while (j >= 0 && (++m.comparacoes, ++m.acessos, v[j] > chave)) {
            v[j + 1] = v[j];
            ++m.trocas;
            ++m.acessos;
            --j;
        }
        v[j + 1] = chave;
        ++m.acessos;
    }
}

// ─────────────────────────────────────────────────────────────────────
//  SELECTION SORT  — O(n²)
// ─────────────────────────────────────────────────────────────────────
void selectionSort(std::vector<int>& v, Metricas& m) {
    size_t n = v.size();
    for (size_t i = 0; i < n - 1; ++i) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j) {
            m.acessos += 2;
            ++m.comparacoes;
            if (v[j] < v[minIdx]) minIdx = j;
        }
        if (minIdx != i) {
            std::swap(v[i], v[minIdx]);
            ++m.trocas;
            m.acessos += 2;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
//  MERGE SORT  — O(n log n) — memória auxiliar O(n)
// ─────────────────────────────────────────────────────────────────────
static void mergePasso(std::vector<int>& v, int l, int mid, int r, Metricas& m) {
    std::vector<int> esq(v.begin() + l, v.begin() + mid + 1);
    std::vector<int> dir(v.begin() + mid + 1, v.begin() + r + 1);
    // Memória auxiliar alocada neste passo
    m.memoriaBytes += (long long)(esq.size() + dir.size()) * sizeof(int);

    size_t i = 0, j = 0;
    int k = l;
    while (i < esq.size() && j < dir.size()) {
        ++m.comparacoes;
        m.acessos += 2;
        if (esq[i] <= dir[j]) { v[k++] = esq[i++]; }
        else                  { v[k++] = dir[j++]; ++m.trocas; }
        ++m.acessos;
    }
    while (i < esq.size()) { v[k++] = esq[i++]; ++m.acessos; }
    while (j < dir.size()) { v[k++] = dir[j++]; ++m.acessos; }
}

static void mergeSortRec(std::vector<int>& v, int l, int r, Metricas& m, int prof) {
    if (l >= r) return;
    m.profRecursao = std::max(m.profRecursao, prof);
    int mid = l + (r - l) / 2;
    mergeSortRec(v, l, mid, m, prof + 1);
    mergeSortRec(v, mid + 1, r, m, prof + 1);
    mergePasso(v, l, mid, r, m);
}

void mergeSort(std::vector<int>& v, Metricas& m) {
    if (!v.empty())
        mergeSortRec(v, 0, (int)v.size() - 1, m, 1);
}

// ─────────────────────────────────────────────────────────────────────
//  QUICK SORT  — O(n log n) médio / O(n²) pior caso (pivô = último)
// ─────────────────────────────────────────────────────────────────────
static int particionar(std::vector<int>& v, int low, int high, Metricas& m) {
    int pivot = v[high];
    ++m.acessos;
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        m.acessos += 2;
        ++m.comparacoes;
        if (v[j] <= pivot) {
            ++i;
            std::swap(v[i], v[j]);
            ++m.trocas;
            m.acessos += 2;
        }
    }
    std::swap(v[i + 1], v[high]);
    ++m.trocas;
    m.acessos += 2;
    return i + 1;
}

static void quickSortRec(std::vector<int>& v, int low, int high, Metricas& m, int prof) {
    if (low >= high) return;
    m.profRecursao = std::max(m.profRecursao, prof);
    int pi = particionar(v, low, high, m);
    quickSortRec(v, low, pi - 1, m, prof + 1);
    quickSortRec(v, pi + 1, high, m, prof + 1);
}

void quickSort(std::vector<int>& v, Metricas& m) {
    if (!v.empty())
        quickSortRec(v, 0, (int)v.size() - 1, m, 1);
}

// ─────────────────────────────────────────────────────────────────────
//  QUICK SORT RANDOMIZADO  — reduz probabilidade do pior caso
// ─────────────────────────────────────────────────────────────────────
static std::mt19937 rngQR(SEED);

static int particionarRand(std::vector<int>& v, int low, int high, Metricas& m) {
    std::uniform_int_distribution<int> d(low, high);
    int ri = d(rngQR);
    std::swap(v[ri], v[high]);
    ++m.trocas;
    m.acessos += 2;
    return particionar(v, low, high, m);
}

static void quickSortRandRec(std::vector<int>& v, int low, int high, Metricas& m, int prof) {
    if (low >= high) return;
    m.profRecursao = std::max(m.profRecursao, prof);
    int pi = particionarRand(v, low, high, m);
    quickSortRandRec(v, low, pi - 1, m, prof + 1);
    quickSortRandRec(v, pi + 1, high, m, prof + 1);
}

void quickSortRand(std::vector<int>& v, Metricas& m) {
    rngQR.seed(SEED);   // seed fixa → reprodutibilidade
    if (!v.empty())
        quickSortRandRec(v, 0, (int)v.size() - 1, m, 1);
}

// ─────────────────────────────────────────────────────────────────────
//  HEAP SORT  — O(n log n) — não estável
// ─────────────────────────────────────────────────────────────────────
static void heapify(std::vector<int>& v, int n, int i, Metricas& m) {
    int maior = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n) { m.acessos += 2; ++m.comparacoes; if (v[l] > v[maior]) maior = l; }
    if (r < n) { m.acessos += 2; ++m.comparacoes; if (v[r] > v[maior]) maior = r; }
    if (maior != i) {
        std::swap(v[i], v[maior]);
        ++m.trocas;
        m.acessos += 2;
        heapify(v, n, maior, m);
    }
}

void heapSort(std::vector<int>& v, Metricas& m) {
    int n = (int)v.size();
    for (int i = n / 2 - 1; i >= 0; --i) heapify(v, n, i, m);
    for (int i = n - 1; i > 0; --i) {
        std::swap(v[0], v[i]);
        ++m.trocas;
        m.acessos += 2;
        heapify(v, i, 0, m);
    }
}

// ─────────────────────────────────────────────────────────────────────
//  SHELL SORT  — O(n log²n) típico (sequência de Knuth implícita)
// ─────────────────────────────────────────────────────────────────────
void shellSort(std::vector<int>& v, Metricas& m) {
    size_t n = v.size();
    for (size_t gap = n / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < n; ++i) {
            int tmp = v[i];
            ++m.acessos;
            size_t j = i;
            while (j >= gap && (++m.comparacoes, ++m.acessos, v[j - gap] > tmp)) {
                v[j] = v[j - gap];
                ++m.trocas;
                ++m.acessos;
                j -= gap;
            }
            v[j] = tmp;
            ++m.acessos;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────
//  STD::SORT (introsort)  e  STD::STABLE_SORT (timsort)
//  Sem instrumentação de contadores internos — apenas tempo
// ─────────────────────────────────────────────────────────────────────
void stdSort(std::vector<int>& v, Metricas&) {
    std::sort(v.begin(), v.end());
}

void stdStableSort(std::vector<int>& v, Metricas&) {
    std::stable_sort(v.begin(), v.end());
}

// ─────────────────────────────────────────────────────────────────────
//  Lista de algoritmos para o runner
// ─────────────────────────────────────────────────────────────────────
std::vector<AlgInfo> listarAlgoritmos() {
    return {
        { "BubbleSort",      bubbleSort,      true  },
        { "InsertionSort",   insertionSort,   true  },
        { "SelectionSort",   selectionSort,   true  },
        { "MergeSort",       mergeSort,       false },
        { "QuickSort",       quickSort,       false },
        { "QuickSortRand",   quickSortRand,   false },
        { "HeapSort",        heapSort,        false },
        { "ShellSort",       shellSort,       false },
        { "std::sort",       stdSort,         false },
        { "std::stableSort", stdStableSort,   false },
    };
}