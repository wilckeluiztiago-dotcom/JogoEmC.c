#include <stdio.h>
#include <string.h>
#include "../include/niveis.h"
#include "../include/dados_mapas.h"
#include "../include/inimigos_avancados.h"
#include "../include/mapa.h"
#include "../include/mapa_clinica.h" /* Necessário para funções de mapa (mapa_destruir, etc) se estiverem lá */ 
// Nota: mapa_clinica.h era o antigo, agora usamos dados_mapas.h gerado
// Mas precisaremos de funcoes de mapa

void niveis_inicializar(SistemaNiveis* sistema) {
    memset(sistema, 0, sizeof(SistemaNiveis));
    sistema->estado.nivel_atual = NIVEL_CLINICA;
    sistema->configs[0] = (ConfigNivel){NIVEL_CLINICA, "A Clinica", "Fuja do hospital maldito", 64, 64, 0,0,0, OBJETIVO_ENCONTRAR_SAIDA, 0, 0, 1, false, NIVEL_FLORESTA};
    sistema->configs[1] = (ConfigNivel){NIVEL_FLORESTA, "A Floresta", "O jardim dos mortos", 64, 64, 0,0,0, OBJETIVO_ENCONTRAR_SAIDA, 0, 0, 2, false, NIVEL_CATACUMBAS};
    sistema->configs[2] = (ConfigNivel){NIVEL_CATACUMBAS, "Catacumbas", "Labirinto de ossos", 64, 64, 0,0,0, OBJETIVO_ENCONTRAR_SAIDA, 0, 0, 3, false, NIVEL_BOSS};
    sistema->configs[3] = (ConfigNivel){NIVEL_BOSS, "Ritual", "Confronte o mal", 64, 64, 0,0,0, OBJETIVO_MATAR_BOSS, 1, 0, 4, true, NIVEL_CLINICA};
}

bool niveis_carregar(SistemaNiveis* sistema, Jogo* jogo, IdNivel nivel_id) {
    if (nivel_id >= NUM_FASES) return false;
    
    // Destruir mapa anterior se existir
    if (jogo->mapa_atual) {
        mapa_destruir(jogo->mapa_atual);
        jogo->mapa_atual = NULL;
    }
    
    // Criar novo mapa
    // Precisamos de uma funcao em mapa.c que cria Mapa a partir de matriz int[64][64]
    // Como mapa_clinica_carregar era hardcoded, vamos fazer um "hack" aqui ou adicionar funcao
    // Ideal: mapa_criar_de_dados(int dados[64][64])
    
    // Por enquanto, vamos acessar estruturas internas do Mapa se possivel ou recriar
    // Como nao temos acesso facil a internals do mapa.c sem mudar o header,
    // Vamos assumir que mapa_criar_de_matriz existe (vou cria-la logo em seguida)
    extern Mapa* mapa_criar_de_matriz(const int matriz[64][64]);
    
    jogo->mapa_atual = mapa_criar_de_matriz(MAPAS[nivel_id]);
    
    // Configurar Player
    jogo->jogador.posicao.x = FASES_INFO[nivel_id].start_x;
    jogo->jogador.posicao.y = FASES_INFO[nivel_id].start_y;
    jogo->jogador.angulo = 0; // Info nao tem angulo, usa 0
    
    // Spawns
    jogo->num_inimigos = 0;
    for(int i=0; i<FASES_INFO[nivel_id].count; i++) {
        Inimigo* ini = &jogo->inimigos[jogo->num_inimigos++];
        ini->posicao.x = FASES_INFO[nivel_id].spawns[i].x;
        ini->posicao.y = FASES_INFO[nivel_id].spawns[i].y;
        ini->tipo = FASES_INFO[nivel_id].spawns[i].tipo;
        inimigo_avancado_inicializar(ini, ini->tipo, ini->posicao);
    }
    
    sistema->estado.nivel_atual = nivel_id;
    sistema->estado.nivel_completo = false;
    
    printf("Nivel carregado: %s\n", sistema->configs[nivel_id].nome);
    return true;
}

void niveis_atualizar(SistemaNiveis* sistema, Jogo* jogo, float delta_time) {
    (void)delta_time;
    
    // Verificar condicao de vitoria/saida
    // Tile 9 = Saida (definido no map_gen)
    int px = (int)jogo->jogador.posicao.x;
    int py = (int)jogo->jogador.posicao.y;
    
    if (mapa_obter_tile(jogo->mapa_atual, px, py) == 9) {
        if (!sistema->transicao_ativa) {
             niveis_avancar(sistema, jogo);
        }
    }
    
    // Boss check
    if (sistema->configs[sistema->estado.nivel_atual].tem_boss) {
        bool boss_vivo = false;
        for(int i=0; i<jogo->num_inimigos; i++) {
            if (jogo->inimigos[i].tipo == INIMIGO_CHEFE && jogo->inimigos[i].vivo) {
                boss_vivo = true; break;
            }
        }
        if (!boss_vivo && !sistema->estado.boss_derrotado) {
            sistema->estado.boss_derrotado = true;
            // Vitoria do jogo ou fim da fase?
            jogo->estado = ESTADO_VITORIA;
        }
    }
}

void niveis_avancar(SistemaNiveis* sistema, Jogo* jogo) {
    IdNivel prox = sistema->configs[sistema->estado.nivel_atual].proximo_nivel;
    if (prox == sistema->estado.nivel_atual || prox >= NUM_FASES) {
        jogo->estado = ESTADO_VITORIA; // Fim de jogo
    } else {
        niveis_carregar(sistema, jogo, prox);
    }
}
