/*
 * BRUXA 3D - Abertura e História de Larissa
 * Autor: Luiz Tiago Wilcke
 * 
 * Tela de abertura com texto rolando contando a história
 */

#ifndef ABERTURA_H
#define ABERTURA_H

#include "tipos.h"

/* Estrutura para texto rolante */
typedef struct {
    const char** linhas;
    int num_linhas;
    float posicao_y;
    float velocidade;
    bool concluida;
} TextoRolante;

/* História da Larissa */
static const char* HISTORIA_LARISSA[] = { // Mantendo nome var para compatibilidade
    "",
    "",
    "",
    "===============================================",
    "          A BRUXA DA CLINICA",
    "===============================================",
    "",
    "",
    "Meu nome e Luna.",
    "",
    "Tenho olhos cor de mel e cabelos negros",
    "como a noite sem lua.",
    "",
    "Desde pequena, eu via coisas que os outros",
    "nao conseguiam ver.",
    "",
    "Sombras que se moviam nos cantos...",
    "Sussurros vindos de lugar nenhum...",
    "Criaturas que me observavam enquanto dormia.",
    "",
    "",
    "Minha familia me achava louca.",
    "",
    "Os medicos disseram que eu tinha",
    "'alucinacoes' e 'delirios'.",
    "",
    "Eles me mandaram para a Clinica Psiquiatrica",
    "Santa Helena, no alto da montanha.",
    "",
    "",
    "Mas eu sabia a verdade.",
    "",
    "Eu nao estava louca.",
    "Eu era uma BRUXA.",
    "",
    "E logo todos saberiam disso.",
    "",
    "",
    "Na primeira noite na clinica,",
    "encontrei algo no porao...",
    "",
    "Uma cabeca de demonio antiga,",
    "presa em correntes de prata.",
    "",
    "Quando a toquei, ela acordou.",
    "",
    "E me escolheu como sua mestra.",
    "",
    "",
    "Agora os portoes do inferno se abriram",
    "dentro da clinica.",
    "",
    "Esqueletos, demonios e criaturas das trevas",
    "tomaram conta de tudo.",
    "",
    "Os medicos e enfermeiros viraram monstros.",
    "",
    "",
    "Com minha cabeca de demonio,",
    "eu disparo bolas de energia magica.",
    "",
    "Eu sou a unica que pode deter essa invasao.",
    "",
    "Eu sou Luna.",
    "Eu sou a Bruxa da Clinica.",
    "",
    "",
    "E esta noite...",
    "",
    "O INFERNO VAI TREMER.",
    "",
    "",
    "",
    "===============================================",
    "      Pressione ENTER para comecar",
    "===============================================",
    "",
    ""
};

#define NUM_LINHAS_HISTORIA (sizeof(HISTORIA_LARISSA) / sizeof(HISTORIA_LARISSA[0]))

/* Inicializa texto rolante */
TextoRolante* texto_rolante_criar(void);

/* Atualiza posição do texto */
void texto_rolante_atualizar(TextoRolante* texto, float delta_time);

/* Renderiza texto na tela */
void texto_rolante_renderizar(TextoRolante* texto, uint32_t* buffer,
                               int largura, int altura);

/* Acelera o texto (quando jogador pressiona tecla) */
void texto_rolante_acelerar(TextoRolante* texto);

/* Verifica se a história terminou */
bool texto_rolante_terminou(TextoRolante* texto);

/* Libera memória */
void texto_rolante_destruir(TextoRolante* texto);

/* ========== Funções de Renderização de Texto ========== */

/* Renderiza um caractere na posição especificada */
void renderizar_caractere(uint32_t* buffer, int buf_largura, int buf_altura,
                          int x, int y, char c, uint32_t cor);

/* Renderiza uma string */
void renderizar_texto(uint32_t* buffer, int buf_largura, int buf_altura,
                      int x, int y, const char* texto, uint32_t cor);

/* Centraliza texto horizontalmente */
int centralizar_texto_x(const char* texto, int largura_tela, int largura_char);

#endif /* ABERTURA_H */
