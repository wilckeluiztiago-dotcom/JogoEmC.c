# BRUXA 3D - A Bruxa da Clínica

**Autor**: Luiz Tiago Wilcke

## Sobre o Jogo
Bruxa 3D é um jogo de tiro em primeira pessoa (FPS) inspirado clássicos como Heretic e Doom. Você controla Luna, uma bruxa que deve escapar de uma clínica psiquiátrica amaldiçoada e enfrentar hordas de monstros sobrenaturais.

## História
Luna acorda presa em uma clínica psiquiátrica dominada por forças malignas. Ela deve usar seu arsenal mágico para lutar contra médicos corrompidos, enfermeiras monstruosas e criaturas das trevas para encontrar a saída e derrotar o mal que habita o local.

## Fases
A campanha conta com 4 níveis distintos:
1.  **A Clínica**: Um labirinto metálico e frio.
2.  **A Floresta**: Uma área externa assombrada.
3.  **Catacumbas**: Túneis de pedra repletos de esqueletos.
4.  **Ritual**: A arena final contra o Chefe.

## Como Jogar

### Controles
-   **W, A, S, D**: Mover
-   **Mouse**: Olhar / Mirar
-   **ESPAÇO**: Atirar
-   **1-6**: Trocar de Arma
-   **E**: Interagir (Portas e Switches)
-   **ESC**: Pausar / Sair

### Objetivo
Encontre o **Portal Verde Neon** em cada fase para avançar para a próxima. O objetivo final é derrotar o Chefe na quarta fase.

## Compilação e Execução (Linux)

### Dependências
-   GCC
-   Make
-   SDL2 (`libsdl2-dev`)
-   SDL2 Image (`libsdl2-image-dev`)
-   Math Library (`-lm`)

### Instalação das dependências (Debian/Ubuntu)
```bash
sudo apt-get install build-essential libsdl2-dev libsdl2-image-dev
```

### Compilar
No terminal, na raiz do projeto, execute:
```bash
make
```

### Rodar
```bash
./bruxa3d
```

---
*Desenvolvido por Luiz Tiago Wilcke - 2025*
