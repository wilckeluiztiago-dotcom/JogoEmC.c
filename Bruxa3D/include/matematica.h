/*
 * BRUXA 3D - Funções Matemáticas
 * Autor: Luiz Tiago Wilcke
 * 
 * Algoritmos matemáticos usados no motor de raycasting
 */

#ifndef MATEMATICA_H
#define MATEMATICA_H

#include "tipos.h"
#include <math.h>

#define PI 3.14159265358979323846f
#define DOIS_PI 6.28318530717958647692f

/* ========== Funções Inline ========== */

static inline float graus_para_radianos(float graus) {
    return graus * PI / 180.0f;
}

static inline float radianos_para_graus(float radianos) {
    return radianos * 180.0f / PI;
}

static inline float normalizar_angulo(float angulo) {
    while (angulo < 0) angulo += DOIS_PI;
    while (angulo >= DOIS_PI) angulo -= DOIS_PI;
    return angulo;
}

static inline float limitar(float valor, float min, float max) {
    if (valor < min) return min;
    if (valor > max) return max;
    return valor;
}

static inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

static inline int min_int(int a, int b) {
    return (a < b) ? a : b;
}

static inline int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static inline float min_float(float a, float b) {
    return (a < b) ? a : b;
}

static inline float max_float(float a, float b) {
    return (a > b) ? a : b;
}

/* ========== Operações com Vetor2D ========== */

static inline Vetor2D vetor2d_criar(float x, float y) {
    return (Vetor2D){x, y};
}

static inline Vetor2D vetor2d_somar(Vetor2D a, Vetor2D b) {
    return (Vetor2D){a.x + b.x, a.y + b.y};
}

static inline Vetor2D vetor2d_subtrair(Vetor2D a, Vetor2D b) {
    return (Vetor2D){a.x - b.x, a.y - b.y};
}

static inline Vetor2D vetor2d_escalar(Vetor2D v, float escala) {
    return (Vetor2D){v.x * escala, v.y * escala};
}

static inline float vetor2d_comprimento(Vetor2D v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

static inline float vetor2d_distancia(Vetor2D a, Vetor2D b) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    return sqrtf(dx * dx + dy * dy);
}

static inline Vetor2D vetor2d_normalizar(Vetor2D v) {
    float comp = vetor2d_comprimento(v);
    if (comp > 0.0001f) {
        return (Vetor2D){v.x / comp, v.y / comp};
    }
    return (Vetor2D){0, 0};
}

static inline float vetor2d_produto_escalar(Vetor2D a, Vetor2D b) {
    return a.x * b.x + a.y * b.y;
}

static inline Vetor2D vetor2d_rotacionar(Vetor2D v, float angulo) {
    float cos_a = cosf(angulo);
    float sin_a = sinf(angulo);
    return (Vetor2D){
        v.x * cos_a - v.y * sin_a,
        v.x * sin_a + v.y * cos_a
    };
}

/* ========== Funções de Ângulo ========== */

static inline float angulo_entre_pontos(Vetor2D origem, Vetor2D destino) {
    return atan2f(destino.y - origem.y, destino.x - origem.x);
}

static inline float diferenca_angulo(float a, float b) {
    float diff = normalizar_angulo(b - a);
    if (diff > PI) diff -= DOIS_PI;
    return diff;
}

#endif /* MATEMATICA_H */
