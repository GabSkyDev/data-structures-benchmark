# =====================================================================
#  Makefile — Benchmark Experimental (Estruturas de Dados / 2026)
# =====================================================================
#  Uso:
#    make          → compila tudo
#    make run      → compila e executa
#    make clean    → remove binários e o CSV gerado
# =====================================================================

CXX      = g++
CXXFLAGS = -O0 -std=c++17 -Wall -Wextra -Isrc/
BUILDDIR = build
SRCDIR   = src
TARGET   = $(BUILDDIR)/benchmark

SRCS = main.cpp       \
       geracao.cpp    \
       ordenacao.cpp  \
       busca.cpp      \
       relatorio.cpp  \
       runner.cpp

# metricas.hpp é header-only, mas listamos por clareza
HDRS = config.hpp    \
       metricas.hpp  \
       geracao.hpp   \
       ordenacao.hpp \
       busca.hpp     \
       relatorio.hpp \
       runner.hpp

SRCS_FULL = $(addprefix $(SRCDIR)/,$(SRCS))
HDRS_FULL = $(addprefix $(SRCDIR)/,$(HDRS))
OBJS = $(addprefix $(BUILDDIR)/,$(SRCS:.cpp=.o))

# ── Regra padrão ─────────────────────────────────────────────────────
all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp $(HDRS_FULL)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# ── Atalhos ──────────────────────────────────────────────────────────
run: all
	./$(TARGET)

clean:
	rm -rf $(BUILDDIR)/*.o $(TARGET) data/resultados_benchmark.csv

.PHONY: all run clean