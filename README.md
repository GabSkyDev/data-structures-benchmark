# Projeto ED - Estruturas de Dados

Projeto de benchmarking e análise de estruturas de dados em C++.

## Estrutura do Projeto

```
Projeto ED/
├── src/                  # Código-fonte (.cpp e .hpp)
│   ├── main.cpp         # Programa principal
│   ├── runner.cpp/hpp   # Executor de testes
│   ├── busca.cpp/hpp    # Implementações de busca
│   ├── ordenacao.cpp/hpp# Algoritmos de ordenação
│   ├── geracao.cpp/hpp  # Geração de dados
│   ├── relatorio.cpp/hpp# Geração de relatórios
│   ├── config.hpp       # Configurações
│   └── metricas.hpp     # Definições de métricas
│
├── docs/                # Documentação do projeto
│   ├── ESTRATEGIA_VISUALIZACAO.md
│   ├── CODIGO_GERAR_VISUALIZACOES.md
│   ├── GUIA_EXPORTACAO_GRAFICOS.md
│   └── RELATORIO_BENCHMARK_ESTRUTURA.md
│
├── data/                # Dados e resultados
│   └── resultados_benchmark.csv
│
├── notebooks/           # Análise com Jupyter
│   └── 01_notebook.ipynb
│
├── build/               # Arquivos compilados
│   ├── benchmark.exe
│   └── main.exe
│
├── output/              # Saída de execução
│
├── Makefile             # Build configuration
└── README.md            # Este arquivo
```

## Compilação

```bash
make
```

## Execução

```bash
./build/main.exe
./build/benchmark.exe
```

## Análise

Veja o notebook em `notebooks/01_notebook.ipynb` para análise e visualizações dos resultados.
