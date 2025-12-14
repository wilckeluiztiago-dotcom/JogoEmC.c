#ifndef BUILD_MATH_H
#define BUILD_MATH_H

#include <stdint.h>
#include <math.h>

/* 
 * Sistema de Ponto Fixo (16.16)
 * Shadow Warrior usava aritmética de ponto fixo para estabilidade e performance.
 * Aqui usamos int32_t onde os 16 bits superiores são a parte inteira
 * e os 16 bits inferiores são a parte fracionária.
 */

typedef int32_t fixed_t;

#define FRACBITS 16
#define FRACUNIT (1 << FRACBITS)

/* Conversões */
#define INT2FIX(x) ((x) << FRACBITS)
#define FLOAT2FIX(x) ((fixed_t)((x) * FRACUNIT))
#define FIX2INT(x) ((x) >> FRACBITS)
#define FIX2FLOAT(x) ((float)(x) / FRACUNIT)

/* Operações */
/* Multiplicação: (A * B) >> 16 */
static inline fixed_t fix_mul(fixed_t a, fixed_t b) {
    return (fixed_t)(((int64_t)a * b) >> FRACBITS);
}

/* Divisão: (A << 16) / B */
static inline fixed_t fix_div(fixed_t a, fixed_t b) {
    return (fixed_t)(((int64_t)a << FRACBITS) / b);
}

/* Constantes Matemáticas em Fixed Point */
#define FIX_PI     205887  /* 3.14159... * 65536 */
#define FIX_TWO_PI 411774

#endif /* BUILD_MATH_H */
