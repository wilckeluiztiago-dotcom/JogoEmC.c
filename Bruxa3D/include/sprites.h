/*
 * BRUXA 3D - Sistema de Sprites Animados
 * Autor: Luiz Tiago Wilcke
 * 
 * Carregamento e animação de sprites com múltiplos frames
 * Algoritmos de billboarding e interpolação estilo Doom
 */

#ifndef SPRITES_H
#define SPRITES_H

#include "tipos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== Funções de Gerenciamento de Imagens ========== */

/* Cria uma imagem vazia */
Imagem* imagem_criar(int largura, int altura);

/* Libera memória de uma imagem */
void imagem_destruir(Imagem* img);

/* Carrega imagem de arquivo PNG */
Imagem* imagem_carregar_png(const char* caminho);

/* Carrega imagem de arquivo PPM/PNG (simplificado) */
Imagem* imagem_carregar(const char* caminho);

/* Define um pixel na imagem */
void imagem_set_pixel(Imagem* img, int x, int y, uint32_t cor);

/* Obtém um pixel da imagem */
uint32_t imagem_get_pixel(Imagem* img, int x, int y);

/* Redimensiona imagem usando interpolação bilinear */
Imagem* imagem_redimensionar(Imagem* img, int nova_largura, int nova_altura);

/* ========== Funções de Animação ========== */

/* Cria uma animação com número de frames */
Animacao* animacao_criar(int num_frames, float tempo_frame, bool em_loop);

/* Libera memória de uma animação */
void animacao_destruir(Animacao* anim);

/* Adiciona frame à animação */
void animacao_adicionar_frame(Animacao* anim, int indice, Imagem* frame);

/* Atualiza animação baseado no delta time */
void animacao_atualizar(Animacao* anim, float delta_time);

/* Obtém frame atual da animação */
Imagem* animacao_obter_frame_atual(Animacao* anim);

/* Reinicia animação */
void animacao_reiniciar(Animacao* anim);

/* ========== Funções de Sprite Animado ========== */

/* Cria sprite animado com múltiplas animações */
SpriteAnimado* sprite_animado_criar(void);

/* Libera memória do sprite */
void sprite_animado_destruir(SpriteAnimado* sprite);

/* Define animação para um estado */
void sprite_animado_set_animacao(SpriteAnimado* sprite, int estado, Animacao* anim);

/* Troca animação atual */
void sprite_animado_trocar_animacao(SpriteAnimado* sprite, int nova_animacao);

/* Atualiza sprite */
void sprite_animado_atualizar(SpriteAnimado* sprite, float delta_time);

/* Obtém frame atual do sprite */
Imagem* sprite_animado_obter_frame(SpriteAnimado* sprite);

/* ========== Geração Procedural de Sprites ========== */

/* Gera sprite da bruxa com variação de cor */
Imagem* gerar_sprite_bruxa(int frame, bool atacando);

/* Gera sprite de esqueleto */
Imagem* gerar_sprite_esqueleto(int frame, EstadoEntidade estado);

/* Gera sprite de zumbi */
Imagem* gerar_sprite_zumbi(int frame, EstadoEntidade estado);

/* Gera sprite de demônio */
Imagem* gerar_sprite_demonio(int frame, EstadoEntidade estado);

/* Gera sprite de mago */
Imagem* gerar_sprite_mago(int frame, EstadoEntidade estado);

/* Gera sprite de médico monstro */
Imagem* gerar_sprite_medico(int frame);

/* Gera sprite de enfermeira monstro */
Imagem* gerar_sprite_enfermeira(int frame);

/* Gera sprite de explosão mágica */
Imagem* gerar_sprite_explosao(int frame);

/* Gera sprite estático para tipo de inimigo (fallback) */
Imagem* gerar_sprite_inimigo(TipoInimigo tipo);

/* Gera sprite de bola de energia */
Imagem* gerar_sprite_projetil(int tipo, int frame);

/* Gera sprite da arma (cabeça de demônio) */
Imagem* gerar_sprite_arma_cabeca_demonio(bool disparando);

/* Gera textura de parede procedural */
Imagem* gerar_textura_parede(int tipo);

#endif /* SPRITES_H */
