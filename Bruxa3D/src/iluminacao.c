/*
 * BRUXA 3D - Sistema de Iluminação Dinâmica
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação do sistema de luzes
 */

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "../include/iluminacao.h"
#include "../include/matematica.h"

/* Inicialização */
void iluminacao_inicializar(SistemaIluminacao* sistema) {
    memset(sistema, 0, sizeof(SistemaIluminacao));
    
    for (int i = 0; i < MAX_LUZES; i++) {
        sistema->luzes[i].ativa = false;
    }
    
    sistema->ambiente = LUZ_AMBIENTE_BASE;
    sistema->cor_ambiente = 0x111122;  /* Azul escuro ambiente */
}

/* Atualização */
void iluminacao_atualizar(SistemaIluminacao* sistema, float delta_time) {
    sistema->num_luzes_ativas = 0;
    
    for (int i = 0; i < MAX_LUZES; i++) {
        LuzPontual* luz = &sistema->luzes[i];
        if (!luz->ativa) continue;
        
        /* Atualizar duração */
        if (luz->duracao > 0) {
            luz->tempo_ativo += delta_time;
            if (luz->tempo_ativo >= luz->duracao) {
                luz->ativa = false;
                continue;
            }
            
            /* Fade out para luzes temporárias */
            float fade = 1.0f - (luz->tempo_ativo / luz->duracao);
            luz->intensidade *= fade;
        }
        
        /* Efeito de flicker (oscilação) para tochas */
        if (luz->flicker > 0) {
            luz->flicker_timer += delta_time * 10.0f;
            float oscilacao = sinf(luz->flicker_timer) * 0.3f + 
                             sinf(luz->flicker_timer * 2.7f) * 0.2f +
                             sinf(luz->flicker_timer * 4.3f) * 0.1f;
            luz->intensidade = 0.7f + oscilacao * luz->flicker;
        }
        
        sistema->num_luzes_ativas++;
    }
}

/* Criar luz */
int iluminacao_criar_luz(SistemaIluminacao* sistema, Vetor2D posicao, 
                         TipoLuz tipo, uint32_t cor, float intensidade, float raio) {
    for (int i = 0; i < MAX_LUZES; i++) {
        if (!sistema->luzes[i].ativa) {
            LuzPontual* luz = &sistema->luzes[i];
            luz->posicao = posicao;
            luz->tipo = tipo;
            luz->cor = cor;
            luz->intensidade = intensidade;
            luz->raio = raio;
            luz->ativa = true;
            luz->duracao = -1;  /* Permanente por padrão */
            luz->tempo_ativo = 0;
            luz->flicker = 0;
            luz->flicker_timer = (float)(rand() % 100) / 10.0f;  /* Fase aleatória */
            
            sistema->num_luzes_ativas++;
            return i;
        }
    }
    return -1;
}

/* Destruir luz */
void iluminacao_destruir_luz(SistemaIluminacao* sistema, int id) {
    if (id >= 0 && id < MAX_LUZES && sistema->luzes[id].ativa) {
        sistema->luzes[id].ativa = false;
        sistema->num_luzes_ativas--;
    }
}

/* Mover luz */
void iluminacao_mover_luz(SistemaIluminacao* sistema, int id, Vetor2D posicao) {
    if (id >= 0 && id < MAX_LUZES && sistema->luzes[id].ativa) {
        sistema->luzes[id].posicao = posicao;
    }
}

/* Calcular iluminação em um ponto */
float iluminacao_calcular_ponto(SistemaIluminacao* sistema, Vetor2D posicao) {
    float luz_total = sistema->ambiente;
    
    for (int i = 0; i < MAX_LUZES; i++) {
        LuzPontual* luz = &sistema->luzes[i];
        if (!luz->ativa) continue;
        
        float dx = posicao.x - luz->posicao.x;
        float dy = posicao.y - luz->posicao.y;
        float dist = sqrtf(dx * dx + dy * dy);
        
        if (dist < luz->raio) {
            /* Atenuação quadrática */
            float atenuacao = 1.0f - (dist / luz->raio);
            atenuacao = atenuacao * atenuacao;  /* Quadrática para look mais natural */
            luz_total += luz->intensidade * atenuacao;
        }
    }
    
    /* Clampar entre 0 e 1 */
    if (luz_total > 1.0f) luz_total = 1.0f;
    if (luz_total < 0.0f) luz_total = 0.0f;
    
    return luz_total;
}

/* Aplicar iluminação a uma cor */
uint32_t iluminacao_aplicar_cor(SistemaIluminacao* sistema, uint32_t cor_base, Vetor2D posicao) {
    float luz = iluminacao_calcular_ponto(sistema, posicao);
    
    uint8_t r = (cor_base >> 16) & 0xFF;
    uint8_t g = (cor_base >> 8) & 0xFF;
    uint8_t b = cor_base & 0xFF;
    
    /* Aplicar luz ambiente base */
    uint8_t ar = (sistema->cor_ambiente >> 16) & 0xFF;
    uint8_t ag = (sistema->cor_ambiente >> 8) & 0xFF;
    uint8_t ab = sistema->cor_ambiente & 0xFF;
    
    /* Misturar cor da luz com a cor base */
    uint32_t cor_luz = 0xFFFFFF;  /* Branco por padrão */
    
    /* Encontrar a luz mais forte neste ponto */
    float luz_mais_forte = 0;
    for (int i = 0; i < MAX_LUZES; i++) {
        LuzPontual* l = &sistema->luzes[i];
        if (!l->ativa) continue;
        
        float dx = posicao.x - l->posicao.x;
        float dy = posicao.y - l->posicao.y;
        float dist = sqrtf(dx * dx + dy * dy);
        
        if (dist < l->raio) {
            float atenuacao = 1.0f - (dist / l->raio);
            float intensidade = l->intensidade * atenuacao;
            if (intensidade > luz_mais_forte) {
                luz_mais_forte = intensidade;
                cor_luz = l->cor;
            }
        }
    }
    
    uint8_t lr = (cor_luz >> 16) & 0xFF;
    uint8_t lg = (cor_luz >> 8) & 0xFF;
    uint8_t lb = cor_luz & 0xFF;
    
    /* Cálculo final */
    int fr = (int)(r * luz + ar * sistema->ambiente * 0.3f);
    int fg = (int)(g * luz + ag * sistema->ambiente * 0.3f);
    int fb = (int)(b * luz + ab * sistema->ambiente * 0.3f);
    
    /* Adicionar tint da luz mais forte */
    if (luz_mais_forte > 0) {
        fr = (int)(fr * 0.7f + (lr * luz_mais_forte * 0.3f));
        fg = (int)(fg * 0.7f + (lg * luz_mais_forte * 0.3f));
        fb = (int)(fb * 0.7f + (lb * luz_mais_forte * 0.3f));
    }
    
    if (fr > 255) fr = 255;
    if (fg > 255) fg = 255;
    if (fb > 255) fb = 255;
    
    return ((uint32_t)fr << 16) | ((uint32_t)fg << 8) | (uint32_t)fb;
}

/* Criar tocha */
int iluminacao_criar_tocha(SistemaIluminacao* sistema, Vetor2D posicao) {
    int id = iluminacao_criar_luz(sistema, posicao, LUZ_TOCHA, 
                                  LUZ_COR_TOCHA, 0.8f, 8.0f);
    if (id >= 0) {
        sistema->luzes[id].flicker = 0.3f;  /* Ativar oscilação */
    }
    return id;
}

/* Criar luz de projétil */
int iluminacao_criar_projetil(SistemaIluminacao* sistema, Vetor2D posicao, uint32_t cor) {
    int id = iluminacao_criar_luz(sistema, posicao, LUZ_PROJETIL, 
                                  cor, 0.6f, 4.0f);
    return id;
}

/* Flash de explosão */
void iluminacao_flash_explosao(SistemaIluminacao* sistema, Vetor2D posicao) {
    int id = iluminacao_criar_luz(sistema, posicao, LUZ_EXPLOSAO, 
                                  LUZ_COR_EXPLOSAO, 1.5f, 12.0f);
    if (id >= 0) {
        sistema->luzes[id].duracao = 0.5f;  /* Duração curta */
    }
}
