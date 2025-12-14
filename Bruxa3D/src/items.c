/*
 * BRUXA 3D - Implementação do Sistema de Items
 * Autor: Luiz Tiago Wilcke
 */

#include "../include/items.h"
#include "../include/matematica.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* ========== Tabela de Informações ========== */

ItemInfo items_info[NUM_TIPOS_ITEMS] = {
    {ITEM_VIDA_PEQUENA, "Frasco de Cristal", 0x0000FF, 10, "Vida +10"},
    {ITEM_VIDA_GRANDE, "Frasco de Quartzo", 0x800080, 25, "Vida +25"},
    {ITEM_MANA_PEQUENA, "Cristal de Varinha", 0xFFFF00, 10, "Mana +10"},
    {ITEM_MANA_GRANDE, "Runas Maiores", 0x00FF00, 50, "Mana +50"},
    {ITEM_MUNICAO_WAND, "Cristal Dourado", 0xFFD700, 20, "Municao Varinha"},
    {ITEM_MUNICAO_CROSSBOW, "Flechas Etereas", 0x00FFFF, 10, "Municao Besta"},
    {ITEM_MUNICAO_BLASTER, "Orbe de Energia", 0x00008B, 15, "Municao Bastao"},
    {ITEM_MUNICAO_PHOENIX, "Orbe de Fogo", 0xFF4500, 5, "Municao Fenix"},
    {ITEM_ARMA_CROSSBOW, "Besta Eterea", 0x00FFFF, 0, "Voce pegou a Besta Eterea!"},
    {ITEM_ARMA_BLASTER, "Bastao Dragao", 0x00FF00, 0, "Voce pegou o Bastao Dragao!"},
    {ITEM_ARMA_PHOENIX, "Cajado Fenix", 0xFF4500, 0, "Voce pegou o Cajado Fenix!"},
    {ITEM_ESCUDO_PRATA, "Escudo de Prata", 0xC0C0C0, 50, "Armadura +50"},
    {ITEM_ESCUDO_ENCHANT, "Escudo Encantado", 0x4169E1, 100, "Armadura +100"},
    {ITEM_ESCUDO_PRATA, "Escudo de Prata", 0xC0C0C0, 50, "Armadura +50"},
    {ITEM_ESCUDO_ENCHANT, "Escudo Encantado", 0x4169E1, 100, "Armadura +100"},
    {ITEM_MAPA, "Pergaminho de Mapa", 0x8B4513, 0, "Mapa da Area Revelado!"},
    {ITEM_POCAO_CURA, "Pocao de Cura", 0xFF0000, 50, "Vida +50"}
};

/* ========== Inicialização ========== */

void items_inicializar(SistemaItems* sistema) {
    memset(sistema, 0, sizeof(SistemaItems));
    sistema->num_items = 0;
}

void items_spawnar(SistemaItems* sistema, TipoItem tipo, float x, float y) {
    if (sistema->num_items >= MAX_ITEMS) return;
    
    Item* item = &sistema->lista[sistema->num_items];
    item->posicao.x = x;
    item->posicao.y = y;
    item->tipo = tipo;
    item->ativo = true;
    item->flutuacao = 0.0f;
    item->timer_anim = (float)(rand() % 100) / 10.0f; /* Fase aleatória */
    
    sistema->num_items++;
}

void items_gerar_mapa(SistemaItems* sistema, Mapa* mapa) {
    /* Gerar items aleatórios em posições livres */
    /* Por simplicidade, vamos iterar tiles e colocar items onde for chão */
    /* Em um jogo real, usaríamos posições de spawn definidas no mapa */
    
    (void)mapa; /* Mapa não usado diretamente por enquanto, usando posições fixas ou aleatórias */
    
    /* Alguns items de teste */
    items_spawnar(sistema, ITEM_VIDA_PEQUENA, 18.5f, 15.5f);
    items_spawnar(sistema, ITEM_MANA_PEQUENA, 20.5f, 15.5f);
    items_spawnar(sistema, ITEM_ARMA_CROSSBOW, 22.5f, 18.5f);
    items_spawnar(sistema, ITEM_ARMA_BLASTER, 30.5f, 20.5f);
    items_spawnar(sistema, ITEM_VIDA_GRANDE, 25.5f, 25.5f);
    items_spawnar(sistema, ITEM_VIDA_GRANDE, 25.5f, 25.5f);
    items_spawnar(sistema, ITEM_MANA_GRANDE, 28.5f, 25.5f);
    items_spawnar(sistema, ITEM_POCAO_CURA, 5.5f, 5.5f); // Spawn de teste
}

/* ========== Efeitos ========== */

void items_aplicar_efeito(TipoItem tipo, Jogo* jogo, SistemaArmas* sistema_armas) {
    ItemInfo* info = &items_info[tipo];
    
    switch (tipo) {
        case ITEM_VIDA_PEQUENA:
        case ITEM_VIDA_GRANDE:
            jogo->jogador.vida += info->valor;
            if (jogo->jogador.vida > VIDA_MAXIMA) jogo->jogador.vida = VIDA_MAXIMA;
            break;
            
        case ITEM_MANA_PEQUENA:
        case ITEM_MANA_GRANDE:
            jogo->jogador.mana += info->valor;
            if (jogo->jogador.mana > MANA_MAXIMA) jogo->jogador.mana = MANA_MAXIMA;
            break;

        case ITEM_POCAO_CURA:
            jogo->jogador.vida += info->valor;
            if (jogo->jogador.vida > VIDA_MAXIMA) jogo->jogador.vida = VIDA_MAXIMA;
            break;
            
        case ITEM_ARMA_CROSSBOW:
            sistema_armas->armas_desbloqueadas[WP_CROSSBOW] = true;
            armas_trocar(sistema_armas, WP_CROSSBOW);
            break;
            
        case ITEM_ARMA_BLASTER:
            sistema_armas->armas_desbloqueadas[WP_BLASTER] = true;
            armas_trocar(sistema_armas, WP_BLASTER);
            break;
            
        case ITEM_ARMA_PHOENIX:
            sistema_armas->armas_desbloqueadas[WP_PHOENIX] = true;
            armas_trocar(sistema_armas, WP_PHOENIX);
            break;
            
        /* Munição não implementada ainda no sistema de armas (assumido infinito ou compartilhado via mana) */
        case ITEM_MUNICAO_WAND:
        case ITEM_MUNICAO_CROSSBOW:
        case ITEM_MUNICAO_BLASTER:
        case ITEM_MUNICAO_PHOENIX:
            jogo->jogador.mana += info->valor; /* Usando mana como municao universal por enquanto */
            if (jogo->jogador.mana > MANA_MAXIMA) jogo->jogador.mana = MANA_MAXIMA;
            break;
            
        default:
            break;
    }
    
    printf("Pegou item: %s\n", info->mensagem);
}

/* ========== Atualização ========== */

/* ========== Atualização ========== */

void items_atualizar(SistemaItems* sistema, Jogo* jogo, SistemaArmas* sistema_armas, float delta_time) {
    for (int i = 0; i < sistema->num_items; i++) {
        Item* item = &sistema->lista[i];
        if (!item->ativo) continue;
        
        /* Animação de flutuação */
        item->timer_anim += delta_time;
        item->flutuacao = sinf(item->timer_anim * 3.0f) * 0.1f;
        
        /* Verificar colisão com jogador */
        float dist = vetor2d_distancia(item->posicao, jogo->jogador.posicao);
        if (dist < 0.5f) {
            /* Pegou o item! */
            items_aplicar_efeito(item->tipo, jogo, sistema_armas);
            item->ativo = false;
        }
    }
}

/* ========== Renderização ========== */

/* Comparador para qsort de items (do mais longe para o mais perto) */
static int comparar_items(const void* a, const void* b) {
    float dist_a = ((const float*)a)[0]; /* Hack: assumindo que o primeiro campo é float distancia */
    float dist_b = ((const float*)b)[0];
    if (dist_b > dist_a) return 1;
    if (dist_b < dist_a) return -1;
    return 0;
}

typedef struct {
    float distancia;
    int indice;
} ItemOrdenado;

void items_renderizar(SistemaItems* sistema, Jogo* jogo, uint32_t* buffer) {
    int largura = LARGURA_TELA;
    int altura = ALTURA_TELA;
    
    /* Lista para ordenação */
    ItemOrdenado ordenados[MAX_ITEMS];
    int num_visiveis = 0;
    
    for (int i = 0; i < sistema->num_items; i++) {
        Item* item = &sistema->lista[i];
        if (!item->ativo) continue;
        
        float dx = item->posicao.x - jogo->jogador.posicao.x;
        float dy = item->posicao.y - jogo->jogador.posicao.y;
        float dist = sqrtf(dx*dx + dy*dy);
        
        ordenados[num_visiveis].distancia = dist;
        ordenados[num_visiveis].indice = i;
        num_visiveis++;
    }
    
    /* Ordenar */
    /* qsort removido, usando bubble sort abaixo por simplicidade e para evitar dependências */
    
    for (int i = 0; i < num_visiveis - 1; i++) {
        for (int j = 0; j < num_visiveis - i - 1; j++) {
            if (ordenados[j].distancia < ordenados[j+1].distancia) {
                ItemOrdenado temp = ordenados[j];
                ordenados[j] = ordenados[j+1];
                ordenados[j+1] = temp;
            }
        }
    }
    
    /* Direção do jogador */
    float dir_x = cosf(jogo->jogador.angulo);
    float dir_y = sinf(jogo->jogador.angulo);
    float plane_x = -dir_y * 0.66f;
    float plane_y = dir_x * 0.66f;
    
    for (int i = 0; i < num_visiveis; i++) {
        Item* item = &sistema->lista[ordenados[i].indice];
        ItemInfo* info = &items_info[item->tipo];
        
        /* Sprite procedural (simples quadrado colorido por enquanto, ou esfera) */
        /* Ideal: carregar sprite real. Placeholder: esfera colorida */
        
        float sprite_x = item->posicao.x - jogo->jogador.posicao.x;
        float sprite_y = item->posicao.y - jogo->jogador.posicao.y;
        
        float inv_det = 1.0f / (plane_x * dir_y - dir_x * plane_y);
        float transform_x = inv_det * (dir_y * sprite_x - dir_x * sprite_y);
        float transform_y = inv_det * (-plane_y * sprite_x + plane_x * sprite_y);
        
        if (transform_y <= 0.1f) continue;
        
        int sprite_tela_x = (int)((largura / 2) * (1 + transform_x / transform_y));
        int sprite_altura = abs((int)(altura / transform_y)) / 2; /* Items são menores */
        int sprite_largura = sprite_altura;
        
        /* Ajuste de altura (flutuação + chão) */
        int v_move = (int)(item->flutuacao * altura / transform_y) + (int)(0.2f * altura / transform_y);
        
        int draw_start_y = -sprite_altura / 2 + altura / 2 + v_move + sprite_altura; /* No chão */
        int draw_end_y = sprite_altura / 2 + altura / 2 + v_move + sprite_altura;
        int draw_start_x = -sprite_largura / 2 + sprite_tela_x;
        int draw_end_x = sprite_largura / 2 + sprite_tela_x;
        
        /* Renderizar pixels (quadrado simples) */
        for (int stripe = draw_start_x; stripe < draw_end_x; stripe++) {
            if (stripe < 0 || stripe >= largura) continue;
            if (transform_y > jogo->z_buffer[stripe]) continue;
            
            for (int y = draw_start_y; y < draw_end_y; y++) {
                if (y < 0 || y >= altura) continue;
                
                /* Desenhar item colorido */
                /* Fazer parecer uma esfera/poção */
                int tex_x = (stripe - draw_start_x) * 64 / sprite_largura;
                int tex_y = (y - draw_start_y) * 64 / (draw_end_y - draw_start_y);
                
                /* Circular */
                float cx = (tex_x - 32) / 32.0f;
                float cy = (tex_y - 32) / 32.0f;
                if (cx*cx + cy*cy > 1.0f) continue;
                
                buffer[y * largura + stripe] = info->cor_base;
            }
        }
    }
}
