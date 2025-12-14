/*
 * BRUXA 3D - Sistema de Partículas
 * Autor: Luiz Tiago Wilcke
 * 
 * Implementação do sistema de efeitos visuais
 */

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "../include/particulas.h"
#include "../include/matematica.h"

/* Funções auxiliares */
static uint32_t lerp_cor(uint32_t cor1, uint32_t cor2, float t) {
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    
    uint8_t r1 = (cor1 >> 16) & 0xFF;
    uint8_t g1 = (cor1 >> 8) & 0xFF;
    uint8_t b1 = cor1 & 0xFF;
    
    uint8_t r2 = (cor2 >> 16) & 0xFF;
    uint8_t g2 = (cor2 >> 8) & 0xFF;
    uint8_t b2 = cor2 & 0xFF;
    
    uint8_t r = (uint8_t)(r1 + (r2 - r1) * t);
    uint8_t g = (uint8_t)(g1 + (g2 - g1) * t);
    uint8_t b = (uint8_t)(b1 + (b2 - b1) * t);
    
    return (r << 16) | (g << 8) | b;
}

static float random_range(float min, float max) {
    return min + ((float)rand() / RAND_MAX) * (max - min);
}

static void configurar_particula_por_tipo(Particula* p, TipoParticula tipo) {
    switch (tipo) {
        case PART_FOGO:
            p->cor_inicial = COR_FOGO_3;
            p->cor_final = COR_FOGO_2;
            p->gravidade = -0.5f;  /* Sobe */
            p->tamanho_inicial = random_range(3, 6);
            break;
            
        case PART_FUMACA:
            p->cor_inicial = COR_FUMACA_2;
            p->cor_final = COR_FUMACA_1;
            p->gravidade = -0.2f;
            p->tamanho_inicial = random_range(4, 8);
            break;
            
        case PART_SANGUE:
            p->cor_inicial = COR_SANGUE_1;
            p->cor_final = COR_SANGUE_2;
            p->gravidade = 2.0f;  /* Cai */
            p->tamanho_inicial = random_range(2, 4);
            break;
            
        case PART_MAGIA:
            p->cor_inicial = COR_MAGIA_1;
            p->cor_final = COR_MAGIA_2;
            p->gravidade = 0;
            p->tamanho_inicial = random_range(2, 5);
            p->vel_rotacao = random_range(-5, 5);
            break;
            
        case PART_FAISCAS:
            p->cor_inicial = COR_FAISCAS;
            p->cor_final = COR_FOGO_1;
            p->gravidade = 1.5f;
            p->tamanho_inicial = random_range(1, 3);
            break;
            
        case PART_GELO:
            p->cor_inicial = COR_GELO_1;
            p->cor_final = COR_GELO_2;
            p->gravidade = 0.5f;
            p->tamanho_inicial = random_range(2, 4);
            break;
            
        case PART_EXPLOSAO:
            p->cor_inicial = COR_FOGO_3;
            p->cor_final = COR_FUMACA_1;
            p->gravidade = -0.3f;
            p->tamanho_inicial = random_range(5, 10);
            break;
            
        case PART_CURA:
            p->cor_inicial = COR_CURA_1;
            p->cor_final = COR_CURA_2;
            p->gravidade = -1.0f;
            p->tamanho_inicial = random_range(2, 4);
            break;
            
        case PART_POEIRA:
            p->cor_inicial = 0x886644;
            p->cor_final = 0x443322;
            p->gravidade = 0.1f;
            p->tamanho_inicial = random_range(1, 3);
            break;
    }
    
    p->tamanho = p->tamanho_inicial;
    p->cor = p->cor_inicial;
}

/* Inicialização */
void particulas_inicializar(SistemaParticulas* sistema) {
    memset(sistema, 0, sizeof(SistemaParticulas));
    
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        sistema->particulas[i].ativa = false;
    }
    
    for (int i = 0; i < MAX_EMISSORES; i++) {
        sistema->emissores[i].ativo = false;
    }
}

/* Encontrar partícula livre */
static Particula* encontrar_particula_livre(SistemaParticulas* sistema) {
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        if (!sistema->particulas[i].ativa) {
            return &sistema->particulas[i];
        }
    }
    /* Se não houver livre, substituir a mais antiga */
    return &sistema->particulas[rand() % MAX_PARTICULAS];
}

/* Criar emissor */
int particulas_criar_emissor(SistemaParticulas* sistema, Vetor2D posicao, 
                             TipoParticula tipo) {
    for (int i = 0; i < MAX_EMISSORES; i++) {
        if (!sistema->emissores[i].ativo) {
            EmissorParticulas* e = &sistema->emissores[i];
            e->posicao = posicao;
            e->tipo = tipo;
            e->ativo = true;
            e->loop = true;
            e->duracao = -1;
            e->tempo_ativo = 0;
            e->timer_emissao = 0;
            e->taxa_emissao = 20.0f;
            e->angulo_min = 0;
            e->angulo_max = 2 * PI;
            e->velocidade_min = 1.0f;
            e->velocidade_max = 3.0f;
            e->vida_min = 0.5f;
            e->vida_max = 1.5f;
            e->tamanho_min = 2.0f;
            e->tamanho_max = 5.0f;
            e->particulas_por_emissao = 1;
            sistema->num_emissores_ativos++;
            return i;
        }
    }
    return -1;
}

/* Destruir emissor */
void particulas_destruir_emissor(SistemaParticulas* sistema, int id) {
    if (id >= 0 && id < MAX_EMISSORES && sistema->emissores[id].ativo) {
        sistema->emissores[id].ativo = false;
        sistema->num_emissores_ativos--;
    }
}

/* Emitir partículas em explosão */
void particulas_emitir_explosao(SistemaParticulas* sistema, Vetor2D posicao, 
                                TipoParticula tipo, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        Particula* p = encontrar_particula_livre(sistema);
        
        p->ativa = true;
        p->posicao = posicao;
        p->tipo = tipo;
        
        float angulo = random_range(0, 2 * PI);
        float velocidade = random_range(2.0f, 6.0f);
        
        p->velocidade.x = cosf(angulo) * velocidade;
        p->velocidade.y = sinf(angulo) * velocidade;
        
        p->vida_maxima = random_range(0.5f, 1.5f);
        p->vida = p->vida_maxima;
        p->alpha = 1.0f;
        p->rotacao = 0;
        p->vel_rotacao = 0;
        
        configurar_particula_por_tipo(p, tipo);
        
        sistema->num_particulas_ativas++;
    }
}

/* Atualização */
void particulas_atualizar(SistemaParticulas* sistema, float delta_time) {
    /* Atualizar emissores */
    for (int i = 0; i < MAX_EMISSORES; i++) {
        EmissorParticulas* e = &sistema->emissores[i];
        if (!e->ativo) continue;
        
        e->tempo_ativo += delta_time;
        
        /* Verificar duração */
        if (e->duracao > 0 && e->tempo_ativo >= e->duracao) {
            particulas_destruir_emissor(sistema, i);
            continue;
        }
        
        /* Emissão */
        e->timer_emissao += delta_time;
        float intervalo = 1.0f / e->taxa_emissao;
        
        while (e->timer_emissao >= intervalo) {
            e->timer_emissao -= intervalo;
            
            for (int j = 0; j < e->particulas_por_emissao; j++) {
                Particula* p = encontrar_particula_livre(sistema);
                
                p->ativa = true;
                p->posicao = e->posicao;
                p->tipo = e->tipo;
                
                float angulo = random_range(e->angulo_min, e->angulo_max);
                float velocidade = random_range(e->velocidade_min, e->velocidade_max);
                
                p->velocidade.x = cosf(angulo) * velocidade;
                p->velocidade.y = sinf(angulo) * velocidade;
                
                p->vida_maxima = random_range(e->vida_min, e->vida_max);
                p->vida = p->vida_maxima;
                p->alpha = 1.0f;
                p->rotacao = 0;
                p->vel_rotacao = 0;
                
                configurar_particula_por_tipo(p, e->tipo);
            }
        }
    }
    
    /* Atualizar partículas */
    sistema->num_particulas_ativas = 0;
    
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        Particula* p = &sistema->particulas[i];
        if (!p->ativa) continue;
        
        /* Física */
        p->velocidade.y += p->gravidade * delta_time;
        p->posicao.x += p->velocidade.x * delta_time;
        p->posicao.y += p->velocidade.y * delta_time;
        
        /* Rotação */
        p->rotacao += p->vel_rotacao * delta_time;
        
        /* Vida */
        p->vida -= delta_time;
        
        if (p->vida <= 0) {
            p->ativa = false;
            continue;
        }
        
        /* Interpolação de cor e tamanho */
        float t = 1.0f - (p->vida / p->vida_maxima);
        p->cor = lerp_cor(p->cor_inicial, p->cor_final, t);
        p->tamanho = p->tamanho_inicial * (1.0f - t * 0.5f);
        p->alpha = p->vida / p->vida_maxima;
        
        sistema->num_particulas_ativas++;
    }
}

/* Renderização */
void particulas_renderizar(SistemaParticulas* sistema, uint32_t* buffer, 
                           int largura, int altura, Jogador* jogador) {
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        Particula* p = &sistema->particulas[i];
        if (!p->ativa) continue;
        
        /* Calcular posição na tela (transformação 3D para 2D) */
        float dx = p->posicao.x - jogador->posicao.x;
        float dy = p->posicao.y - jogador->posicao.y;
        
        float cos_ang = cosf(jogador->angulo);
        float sin_ang = sinf(jogador->angulo);
        
        /* Transformar para espaço da câmera */
        float transform_x = dx * cos_ang + dy * sin_ang;
        float transform_y = -dx * sin_ang + dy * cos_ang;
        
        /* Não renderizar se atrás da câmera */
        if (transform_y <= 0.1f) continue;
        
        /* Projeção */
        float inv_dist = 1.0f / transform_y;
        int tela_x = (int)((largura / 2) * (1 + transform_x * inv_dist));
        int tela_y = altura / 2;  /* Partículas no nível do chão por padrão */
        
        /* Tamanho na tela */
        int tamanho_tela = (int)(p->tamanho * altura * inv_dist * 0.1f);
        if (tamanho_tela < 1) tamanho_tela = 1;
        if (tamanho_tela > 50) tamanho_tela = 50;
        
        /* Cor com alpha */
        uint32_t cor = p->cor;
        uint8_t r = (uint8_t)(((cor >> 16) & 0xFF) * p->alpha);
        uint8_t g = (uint8_t)(((cor >> 8) & 0xFF) * p->alpha);
        uint8_t b = (uint8_t)((cor & 0xFF) * p->alpha);
        uint32_t cor_final = (r << 16) | (g << 8) | b;
        
        /* Desenhar partícula como quadrado */
        for (int py = -tamanho_tela/2; py <= tamanho_tela/2; py++) {
            for (int px = -tamanho_tela/2; px <= tamanho_tela/2; px++) {
                int sx = tela_x + px;
                int sy = tela_y + py;
                
                if (sx >= 0 && sx < largura && sy >= 0 && sy < altura) {
                    /* Blend aditivo simples */
                    uint32_t cor_fundo = buffer[sy * largura + sx];
                    uint8_t fr = (cor_fundo >> 16) & 0xFF;
                    uint8_t fg = (cor_fundo >> 8) & 0xFF;
                    uint8_t fb = cor_fundo & 0xFF;
                    
                    int nr = fr + r; if (nr > 255) nr = 255;
                    int ng = fg + g; if (ng > 255) ng = 255;
                    int nb = fb + b; if (nb > 255) nb = 255;
                    
                    buffer[sy * largura + sx] = (nr << 16) | (ng << 8) | nb;
                }
            }
        }
    }
}

/* Efeitos pré-definidos */
void efeito_explosao_fogo(SistemaParticulas* sistema, Vetor2D posicao) {
    particulas_emitir_explosao(sistema, posicao, PART_EXPLOSAO, 30);
    particulas_emitir_explosao(sistema, posicao, PART_FAISCAS, 15);
    particulas_emitir_explosao(sistema, posicao, PART_FUMACA, 10);
}

void efeito_sangue(SistemaParticulas* sistema, Vetor2D posicao, Vetor2D direcao) {
    for (int i = 0; i < 15; i++) {
        Particula* p = encontrar_particula_livre(sistema);
        
        p->ativa = true;
        p->posicao = posicao;
        p->tipo = PART_SANGUE;
        
        float angulo = atan2f(direcao.y, direcao.x) + random_range(-0.5f, 0.5f);
        float velocidade = random_range(2.0f, 5.0f);
        
        p->velocidade.x = cosf(angulo) * velocidade;
        p->velocidade.y = sinf(angulo) * velocidade;
        
        p->vida_maxima = random_range(0.3f, 0.8f);
        p->vida = p->vida_maxima;
        p->alpha = 1.0f;
        p->rotacao = 0;
        p->vel_rotacao = 0;
        
        configurar_particula_por_tipo(p, PART_SANGUE);
    }
}

void efeito_magia(SistemaParticulas* sistema, Vetor2D posicao, uint32_t cor) {
    for (int i = 0; i < 20; i++) {
        Particula* p = encontrar_particula_livre(sistema);
        
        p->ativa = true;
        p->posicao = posicao;
        p->tipo = PART_MAGIA;
        
        float angulo = random_range(0, 2 * PI);
        float velocidade = random_range(1.0f, 3.0f);
        
        p->velocidade.x = cosf(angulo) * velocidade;
        p->velocidade.y = sinf(angulo) * velocidade;
        
        p->vida_maxima = random_range(0.5f, 1.0f);
        p->vida = p->vida_maxima;
        p->alpha = 1.0f;
        p->rotacao = 0;
        p->vel_rotacao = random_range(-3, 3);
        
        p->cor_inicial = cor;
        p->cor_final = cor;
        p->gravidade = 0;
        p->tamanho_inicial = random_range(2, 4);
        p->tamanho = p->tamanho_inicial;
        p->cor = cor;
    }
}

void efeito_cura(SistemaParticulas* sistema, Vetor2D posicao) {
    particulas_emitir_explosao(sistema, posicao, PART_CURA, 25);
}

void efeito_gelo(SistemaParticulas* sistema, Vetor2D posicao) {
    particulas_emitir_explosao(sistema, posicao, PART_GELO, 20);
}

void efeito_impacto(SistemaParticulas* sistema, Vetor2D posicao, TipoParticula tipo) {
    particulas_emitir_explosao(sistema, posicao, tipo, 10);
}

void efeito_tocha(SistemaParticulas* sistema, Vetor2D posicao) {
    int id = particulas_criar_emissor(sistema, posicao, PART_FOGO);
    if (id >= 0) {
        EmissorParticulas* e = &sistema->emissores[id];
        e->angulo_min = -PI/4 + PI;
        e->angulo_max = PI/4 + PI;
        e->velocidade_min = 0.5f;
        e->velocidade_max = 1.5f;
        e->taxa_emissao = 15.0f;
        e->vida_min = 0.3f;
        e->vida_max = 0.7f;
    }
}
