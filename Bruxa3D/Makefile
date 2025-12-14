# BRUXA 3D - Makefile
# Autor: Luiz Tiago Wilcke
# Jogo FPS estilo Heretic com a bruxa Larissa

CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include
LDFLAGS = -lSDL2 -lSDL2_image -lm

# Diretórios
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Arquivos fonte
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/raycasting.c \
       $(SRC_DIR)/sprites.c \
       $(SRC_DIR)/abertura.c \
       $(SRC_DIR)/mapa.c \
       $(SRC_DIR)/ia.c \
       $(SRC_DIR)/armas.c \
       $(SRC_DIR)/items.c \
       $(SRC_DIR)/portas.c \
       $(SRC_DIR)/switches.c \
       $(SRC_DIR)/particulas.c \
       $(SRC_DIR)/iluminacao.c \
       $(SRC_DIR)/inimigos_avancados.c \
       $(SRC_DIR)/magias.c \
       $(SRC_DIR)/inventario.c \
       $(SRC_DIR)/audio.c \
       $(SRC_DIR)/niveis.c \
       $(SRC_DIR)/savegame.c

# Arquivos objeto
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

# Executável
TARGET = bruxa3d

# Regra principal
all: $(BUILD_DIR) $(TARGET)

# Criar diretório de build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Linkar executável
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "==============================================="
	@echo "  Compilacao concluida: $(TARGET)"
	@echo "  Execute: ./$(TARGET)"
	@echo "==============================================="

# Compilar arquivos objeto
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpar
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Executar
run: $(TARGET)
	./$(TARGET)

# Instalar dependências (Debian/Ubuntu)
deps:
	sudo apt-get install libsdl2-dev libsdl2-image-dev

.PHONY: all clean run deps
