CC = gcc
CFLAGS = -Wall
LDFLAGS = -lGL -lGLU -lglut -lm

# Locale para os menus com acentos
LOCALE = LANG=pt_BR.ISO-8859-1

# Lista dos arquivos .c
SOURCES = 2024-basicGlMousePolygonTransform.c basicGlutGlCurvaFechadaTransformaTRAB2025.c hello_glut.c

# Nome dos executáveis (sem .c)
TARGETS = $(SOURCES:.c=)

# Prefixa bin/
BIN_TARGETS = $(addprefix bin/,$(TARGETS))

# Compila todos (sem executar)
build: $(BIN_TARGETS)

# Compila e executa (ex: make hello_glut)
%: bin/%
	@echo "Executando $< com locale pt_BR.ISO-8859-1..."
	@$(LOCALE) ./$<

# Compilação de cada arquivo
bin/%: %.c | bin
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

# Cria a pasta bin se não existir
bin:
	mkdir -p bin

# Limpa os executáveis
clean:
	rm -rf bin
