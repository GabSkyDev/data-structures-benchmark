# Benchmark de Estruturas de Dados — C++

Projeto experimental de benchmarking comparativo de **10 algoritmos de ordenação** em diferentes cenários (aleatório, ordenado, reverso, parcialmente ordenado) com análise estatística e visualizações.

**Prof. Israel Florentino** | Faculdade Engenheiro Salvador Arena | 2026

---

## Artigo Científico

### Relatório Completo

Um **artigo científico completo** foi desenvolvido a partir deste projeto experimental:

📄 **[Relatório - Benchmark_Experimental.pdf](Relatório%20-%20Benchmark_Experimental.pdf)**

**Autores:** Gabriel Lima, Lucas Chaves  
**Título:** Projeto: Benchmark Experimental  
**Ano:** 2026

#### 📚 Principais Seções do Artigo

1. **Introdução** — Contextualização da importância de algoritmos eficientes
2. **Fundamentação Teórica** — Conceitos de complexidade assintótica (O(n²) vs O(n log n))
3. **Modelo RAM** — Critérios de contagem de operações (comparações e trocas)
4. **Ambiente de Execução** — Especificações do hardware (Intel i7-1165G7, 16 GB RAM)
5. **Metodologia Experimental** — Configuração de testes (30 repetições, 6 cenários, 7 tamanhos)
6. **Resultados e Análise Estatística** — Tabelas, gráficos, heatmaps e scatter plots
7. **Teoria vs Prática** — Discussão dos desvios entre análise teórica e resultados empíricos
8. **Conclusões** — Recomendações de algoritmos por cenário

#### 🎯 Principais Descobertas

| Descoberta | Detalhes |
|-----------|----------|
| **Hierarquia Confirmada** | Algoritmos O(n log n) são **100-300× mais rápidos** que O(n²) para n=10.000 |
| **Melhor Escolha** | `std::sort` é a melhor opção em **5 de 6 cenários** testados |
| **Exceção** | `InsertionSort` é superior em dados **já ordenados** (O(n)) |
| **Importância de Implementação** | `QuickSort` com pivô fixo degradou para O(n²) em dados ordenados; versão randomizada manteve O(n log n) |
| **Efeitos de Hardware** | Cache, localidade de memória e custo das trocas afetam desempenho além da teoria |

#### 📊 Cobertura Experimental

- **10 Algoritmos**: BubbleSort, InsertionSort, SelectionSort, MergeSort, QuickSort, QuickSortRand, HeapSort, ShellSort, std::sort, std::stableSort
- **6 Cenários**: Aleatório, Alta Repetição, Gaussiano, Ordenado, Parcialmente Ordenado (80%), Reverso
- **7 Tamanhos**: 1K, 5K, 10K, 50K, 100K, 500K, 1M elementos
- **30 Repetições**: Por configuração, totalizando **12.600+ testes**
- **Métricas**: Tempo de execução, comparações, trocas, desvio padrão, coeficiente de variação

---

## 📋 Requisitos

### Compilador
- **g++** com suporte a **C++17** (versão 6.3.0+)

### Sistema Operacional
- **Windows**: via PowerShell ou WSL
- **Linux/macOS**: via Makefile
- **WSL (Windows Subsystem for Linux)**: via Makefile

### Análise de Dados
- **Python 3.8+** com:
  - `pandas` (leitura/manipulação CSV)
  - `matplotlib` e `seaborn` (visualização)
  - `jupyter` (análise interativa)

---

## 🚀 Quick Start

### Windows (PowerShell)
```powershell
# 1. Compilar
./build.ps1

# 2. Executar benchmark (gera resultados_benchmark.csv)
./build\benchmark.exe

# 3. Análise no Jupyter
jupyter notebook notebooks/01_notebook.ipynb
```

### Linux/macOS (Makefile)
```bash
# 1. Compilar
make

# 2. Executar benchmark
make run

# 3. Limpeza (opcional)
make clean

# 4. Análise no Jupyter
jupyter notebook notebooks/01_notebook.ipynb
```

### WSL (Windows com Linux)
```bash
# Mesmos comandos do Linux/macOS
make
make run
jupyter notebook notebooks/01_notebook.ipynb
```

### 📖 Ler o Artigo

Após clonar o repositório, abra o documento PDF:
```
Relatório - Benchmark_Experimental.pdf
```

Este arquivo contém toda a análise científica, gráficos, tabelas e conclusões baseadas nos dados deste projeto.

---

## 📁 Estrutura do Projeto

```
├── src/                           # Código-fonte C++
│   ├── main.cpp                  # Ponto de entrada
│   ├── config.hpp                # Configurações globais (seed, repetições, tamanhos)
│   ├── runner.cpp/hpp            # Coordenador de benchmarks
│   ├── geracao.cpp/hpp           # Geração de vetores aleatórios
│   ├── ordenacao.cpp/hpp         # 10 algoritmos de ordenação
│   ├── busca.cpp/hpp             # Algoritmos de busca (sequencial, binária)
│   ├── relatorio.cpp/hpp         # Exportação para CSV
│   └── metricas.hpp              # Cálculos estatísticos
│
├── notebooks/
│   └── 01_notebook.ipynb         # Análise e visualizações (Jupyter)
│
├── build/                         # Arquivos compilados (gerado)
│   ├── benchmark.exe             # Executável (Windows)
│   └── *.o                       # Objetos compilados
│
├── Makefile                       # Build para Linux/macOS/WSL
├── build.ps1                      # Build para Windows PowerShell
├── resultados_benchmark.csv       # Resultados do benchmark (gerado)
└── README.md                      # Este arquivo
```

---

## ⚙️ Build System

### Makefile (Unix/Linux/macOS/WSL)

| Comando | Descrição |
|---------|-----------|
| `make` | Compila apenas |
| `make run` | Compila e executa |
| `make clean` | Remove binários e CSV |

**Flags de compilação:**
- `-O0`: Sem otimização (medem-se algoritmos, não compilador)
- `-std=c++17`: Padrão C++17
- `-Wall -Wextra`: Avisos rigorosos

### build.ps1 (Windows PowerShell)

```powershell
./build.ps1          # Compila
./build.ps1 run      # Compila e executa
```

**Automatiza:**
- Criação do diretório `build/`
- Compilação individual de cada arquivo `.cpp`
- Linkagem final
- Limpeza de falhas anteriores

---

## 🔧 Configurações Globais

Editar `src/config.hpp`:

```cpp
static const unsigned int SEED       = 42;       // Reprodutibilidade
static const int REPETICOES          = 30;       // Rodadas por teste
static const long long LIMITE_NS_LENTO = 60e9;   // Timeout O(n²)
static const std::vector<size_t> TAMANHOS = {
    1'000, 5'000, 10'000  // Tamanhos de arrays
};
```

---

## 📊 Fluxo de Execução

### 1️⃣ Compilação → Geração de Dados

**Entrada:** Código-fonte C++  
**Saída:** Executável `benchmark.exe`

```bash
# Windows
./build.ps1

# Linux/macOS
make
```

### 2️⃣ Execução do Benchmark

**Entrada:** `config.hpp` (seed, repetições, tamanhos)  
**Saída:** `resultados_benchmark.csv` (~30 KB)  
**Tempo:** ~5-10 minutos

```bash
# Windows
./build\benchmark.exe

# Linux/macOS/WSL
./build/benchmark
```

**O que é testado:**
- 10 algoritmos (BubbleSort, InsertionSort, SelectionSort, MergeSort, QuickSort, QuickSortRand, HeapSort, ShellSort, std::sort, std::stableSort)
- 5 cenários (Aleatório, Ordenado, Reverso, Parcial80, Parcial20)
- 3 tamanhos de array (1.000, 5.000, 10.000 elementos)
- 30 repetições por configuração
- **Total:** 10 × 5 × 3 × 30 = 4.500 testes

### 3️⃣ Análise e Visualização

**Entrada:** `resultados_benchmark.csv`  
**Saída:** Gráficos, tabelas, recomendações

```bash
jupyter notebook notebooks/01_notebook.ipynb
```

**Análises incluídas:**
- Tabela de tempos médios por algoritmo e tamanho
- Gráficos de performance por cenário
- Heatmap tempo vs algoritmo vs cenário
- Box plots de variabilidade
- Scatter: tempo vs número de comparações
- Rankings de performance
- Resumo executivo com recomendações

---

## 📈 Saída do Benchmark

### Arquivo CSV: `resultados_benchmark.csv`

Colunas:

| Coluna | Descrição |
|--------|-----------|
| `Algoritmo` | Nome do algoritmo |
| `Cenario` | Tipo de dados (Aleatório, Ordenado, etc) |
| `Tamanho` | Elementos no array |
| `Tempo_Media_ns` | Tempo médio (nanosegundos) |
| `Tempo_DP` | Desvio padrão |
| `Tempo_CV` | Coeficiente de variação (%) |
| `Comp_Media` | Comparações médias |
| `Trocas_Media` | Trocas/movimentações médias |
| `Tempo_IC95*` | Intervalo de confiança 95% |

### Resultados Esperados

Após executar o benchmark, você obterá:

1. **Arquivo CSV** (`resultados_benchmark.csv`) com dados brutos
2. **Console output** mostrando progresso de cada teste
3. **Dados prontos para análise** no Jupyter Notebook

Os resultados correspondem exatamente aos apresentados no **Artigo Científico** (Seção 5), onde você encontrará:
- Tabela 1: Tempos médios por algoritmo
- Figura 1: Rankings de performance
- Figura 2: Impacto de diferentes cenários
- Figura 3: Mapa de calor de execução
- Figura 4: Evolução de performance com tamanho do array
- Figura 5: Relação entre comparações e tempo real

---

## 🐛 Troubleshooting

| Problema | Solução |
|----------|---------|
| `make: command not found` | Instale `make` (Linux/macOS) ou use WSL |
| `g++: command not found` | Instale o compilador g++ |
| `./build.ps1` não roda (Windows) | Execute como admin ou use `powershell -ExecutionPolicy Bypass -File build.ps1` |
| CSV não é gerado | Verifique se tem permissão de escrita no diretório |
| Benchmark muito lento | Reduza `TAMANHOS` e `REPETICOES` em `config.hpp` |

---

## 📝 Exemplos de Uso

### Recompilar após mudanças no código
```bash
# Windows
./build.ps1

# Linux/macOS
make clean && make
```

### Rodar apenas um tamanho (editar config.hpp)
```cpp
inline const std::vector<size_t> TAMANHOS = { 1000 };  // Apenas 1000 elementos
```

### Aumentar repetições para maior precisão (editar config.hpp)
```cpp
static const int REPETICOES = 100;  // Ao invés de 30
```

---

## 📚 Documentação Adicional

- Notebook `01_notebook.ipynb` — Análise interativa com código Python

### 📖 Roteiro de Leitura Recomendado

Para entender melhor o projeto e seus resultados, sugerimos a seguinte ordem de leitura:

1. **Este README** (visão geral e quick start)
2. **Artigo PDF** — Seções na ordem:
   - Resumo/Abstract (visão geral)
   - Seção 2: Fundamentação Teórica (conceitos)
   - Seção 3: Modelo RAM (metodologia)
   - Seção 4: Metodologia Experimental (como foi testado)
   - Seção 5: Resultados e Análise Estatística (gráficos e dados)
   - Seção 6: Teoria vs Prática (insights importantes)
   - Conclusão (recomendações)

3. **Notebook Jupyter** — Para explorar os dados interativamente:
   ```bash
   jupyter notebook notebooks/01_notebook.ipynb
   ```

4. **Código-fonte** — Em `src/` para entender a implementação dos algoritmos

---

## 🎓 Resumo Executivo

**Este projeto implementa um benchmark experimental rigoroso que:**

✅ Testa 10 algoritmos de ordenação em 6 cenários diferentes  
✅ Coleta 12.600+ medições com precisão estatística  
✅ Compara resultados empíricos com análise assintótica (Big O)  
✅ Produz um artigo científico com gráficos e recomendações  
✅ Demonstra que **teoria e prática convergem**, com insights sobre efeitos de hardware  

**Para aprofundar em qualquer aspecto, consulte o Artigo Científico** — ele contém toda a fundamentação teórica, metodologia, resultados e discussão necessária para compreensão completa.

