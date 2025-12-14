/*
 * BRUXA 3D - Implementação do Sistema de IA (baseado no Heretic)
 * Autor: Luiz Tiago Wilcke
 * 
 * Adaptação completa dos algoritmos de P_ENEMY.C do Heretic original
 */

#include "../include/estadoia.h"
#include "../include/matematica.h"
#include "../include/mapa_clinica.h"
#include "../include/mapa.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ========== Tabelas de Direção (do Heretic) ========== */

dirtype_t direcao_oposta[9] = {
    DI_WEST, DI_SOUTHWEST, DI_SOUTH, DI_SOUTHEAST,
    DI_EAST, DI_NORTHEAST, DI_NORTH, DI_NORTHWEST,
    DI_NODIR
};

dirtype_t diagonais[4] = {
    DI_NORTHWEST, DI_NORTHEAST, DI_SOUTHWEST, DI_SOUTHEAST
};

/* Velocidades normalizadas (FRACUNIT = 1.0 em float) */
float velocidade_x[8] = {1.0f, 0.707f, 0.0f, -0.707f, -1.0f, -0.707f, 0.0f, 0.707f};
float velocidade_y[8] = {0.0f, 0.707f, 1.0f, 0.707f, 0.0f, -0.707f, -1.0f, -0.707f};

/* ========== Tabela de Informações de Monstros ========== */

MobjInfo mobjinfo[NUM_TIPOS_INIMIGOS] = {
    /* INIMIGO_ESQUELETO (como Imp/Gargoyle do Heretic) */
    {
        .vida = 40,
        .velocidade = 10,
        .dano_melee = 5,
        .dano_missile = 3,
        .distancia_alerta = 12.0f,
        .distancia_melee = 1.5f,
        .reactiontime = 8,
        .painchance = 128,
        .cor_base = 0xCCCCCC,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL,
        .nome = "Esqueleto"
    },
    /* INIMIGO_ZUMBI (como Mummy/Golem do Heretic) */
    {
        .vida = 80,
        .velocidade = 6,
        .dano_melee = 12,
        .dano_missile = 0,  /* Só melee */
        .distancia_alerta = 10.0f,
        .distancia_melee = 1.5f,
        .reactiontime = 12,
        .painchance = 64,
        .cor_base = 0x556B2F,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL,
        .nome = "Zumbi"
    },
    /* INIMIGO_DEMONIO (como Knight do Heretic) */
    {
        .vida = 200,
        .velocidade = 8,
        .dano_melee = 20,
        .dano_missile = 10,
        .distancia_alerta = 15.0f,
        .distancia_melee = 2.0f,
        .reactiontime = 10,
        .painchance = 50,
        .cor_base = 0x8B0000,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL,
        .nome = "Demonio"
    },
    /* INIMIGO_MAGO (como Wizard/Disciple do Heretic) */
    {
        .vida = 60,
        .velocidade = 12,
        .dano_melee = 8,
        .dano_missile = 15,
        .distancia_alerta = 20.0f,
        .distancia_melee = 1.2f,
        .reactiontime = 6,
        .painchance = 180,
        .cor_base = 0x4B0082,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL | MF_FLOAT,
        .nome = "Mago"
    },
    /* INIMIGO_MEDICO (como Beast/Weredragon) */
    {
        .vida = 150,
        .velocidade = 14,
        .dano_melee = 15,
        .dano_missile = 8,
        .distancia_alerta = 18.0f,
        .distancia_melee = 1.5f,
        .reactiontime = 4,
        .painchance = 100,
        .cor_base = 0xFFFFFF,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL,
        .nome = "Medico Maldito"
    },
    /* INIMIGO_ENFERMEIRA (como Snake/Ophidian) */
    {
        .vida = 100,
        .velocidade = 10,
        .dano_melee = 10,
        .dano_missile = 12,
        .distancia_alerta = 16.0f,
        .distancia_melee = 1.2f,
        .reactiontime = 8,
        .painchance = 140,
        .cor_base = 0xFFC0CB,
        .flags = MF_SOLID | MF_SHOOTABLE | MF_COUNTKILL,
        .nome = "Enfermeira Possuida"
    }
};

/* ========== Gerador de Números Aleatórios (P_Random do Heretic) ========== */

static int prndindex = 0;
static const unsigned char rndtable[256] = {
    0,   8, 109, 220, 222, 241, 149, 107,  75, 248, 254, 140,  16,  66,
    74,  21, 211,  47,  80, 242, 154,  27, 205, 128, 161,  89,  77,  36,
    95, 110,  85,  48, 212, 140, 211, 249,  22,  79, 200,  50,  28, 188,
    52, 140, 202, 120,  68, 145,  62,  70, 184, 190,  91, 197, 152, 224,
    149, 104,  25, 178, 252, 182, 202, 182, 141, 197,   4,  81, 181, 242,
    145,  42,  39, 227, 156, 198, 225, 193, 219,  93, 122, 175, 249,   0,
    175, 143,  70, 239,  46, 246, 163,  53, 163, 109, 168, 135,   2, 235,
    25,  92,  20, 145, 138,  77,  69, 166,  78, 176, 173, 212, 166, 113,
    94, 161,  41,  50, 239,  49, 111, 164,  70,  60,   2,  37, 171,  75,
    136, 156,  11,  56,  42, 146, 138, 229,  73, 146,  77,  61,  98, 196,
    135, 106,  63, 197, 195,  86,  96, 203, 113, 101, 170, 247, 181, 113,
    80, 250, 108,   7, 255, 237, 129, 226,  79, 107, 112, 166, 103, 241,
    24, 223, 239, 120, 198,  58,  60,  82, 128,   3, 184,  66, 143, 224,
    145, 224,  81, 206, 163,  45,  63,  90, 168, 114,  59,  33, 159,  95,
    28, 139, 123,  98, 125, 196,  15,  70, 194, 253,  54,  14, 109, 226,
    71,  17, 161,  93, 186,  87, 244, 138,  20,  52, 123, 251,  26,  36,
    17,  46,  52, 231, 232,  76,  31, 221,  84,  37, 216, 165, 212, 106,
    197, 242,  98,  43,  39, 175, 254, 145, 190,  84, 118, 222, 187, 136,
    120, 163, 236, 249
};

int IA_Random(void) {
    prndindex = (prndindex + 1) & 0xff;
    return rndtable[prndindex];
}

/* ========== Funções Utilitárias ========== */

float IA_AnguloParaAlvo(Inimigo* actor, Vetor2D alvo) {
    float dx = alvo.x - actor->posicao.x;
    float dy = alvo.y - actor->posicao.y;
    return atan2f(dy, dx);
}

float IA_DistanciaParaAlvo(Inimigo* actor, Vetor2D alvo) {
    float dx = alvo.x - actor->posicao.x;
    float dy = alvo.y - actor->posicao.y;
    return sqrtf(dx * dx + dy * dy);
}

/* ========== Verificação de Linha de Visão ========== */

bool P_CheckSight(Inimigo* actor, Vetor2D target, Jogo* jogo) {
    float dx = target.x - actor->posicao.x;
    float dy = target.y - actor->posicao.y;
    float dist = sqrtf(dx * dx + dy * dy);
    
    if (dist < 0.1f) return true;
    
    /* Normalizar direção */
    dx /= dist;
    dy /= dist;
    
    /* Raycasting simples para verificar obstáculos */
    float step = 0.5f;
    float x = actor->posicao.x;
    float y = actor->posicao.y;
    
    for (float d = step; d < dist; d += step) {
        x = actor->posicao.x + dx * d;
        y = actor->posicao.y + dy * d;
        
        int tile_x = (int)x;
        int tile_y = (int)y;
        
        if (tile_x < 0 || tile_x >= MAPA_LARGURA || 
            tile_y < 0 || tile_y >= MAPA_ALTURA) {
            return false;
        }
        
        if (jogo->mapa_atual->tiles[tile_y][tile_x] > 0) {
            return false;  /* Parede bloqueando */
        }
    }
    
    return true;
}

/* ========== Verificações de Alcance de Ataque ========== */

bool P_CheckMeleeRange(Inimigo* actor, Jogo* jogo) {
    if (!actor->vivo) return false;
    
    float dist = IA_DistanciaParaAlvo(actor, jogo->jogador.posicao);
    MobjInfo* info = &mobjinfo[actor->tipo];
    
    if (dist >= info->distancia_melee + 0.5f) {
        return false;
    }
    
    /* Verificar se pode ver o jogador */
    if (!P_CheckSight(actor, jogo->jogador.posicao, jogo)) {
        return false;
    }
    
    return true;
}

bool P_CheckMissileRange(Inimigo* actor, Jogo* jogo) {
    if (!actor->vivo) return false;
    
    MobjInfo* info = &mobjinfo[actor->tipo];
    
    /* Sem ataque à distância? */
    if (info->dano_missile <= 0) {
        return false;
    }
    
    /* Verificar visão */
    if (!P_CheckSight(actor, jogo->jogador.posicao, jogo)) {
        return false;
    }
    
    /* Se foi atingido, atacar imediatamente */
    if (actor->flags & MF_JUSTHIT) {
        actor->flags &= ~MF_JUSTHIT;
        return true;
    }
    
    /* Tempo de reação */
    if (actor->reactiontime > 0) {
        return false;
    }
    
    float dist = IA_DistanciaParaAlvo(actor, jogo->jogador.posicao);
    
    /* Sem ataque melee, atira com mais frequência */
    if (info->dano_melee <= 0) {
        dist -= 3.0f;
    }
    
    if (dist < 0) dist = 0;
    if (dist > 20.0f) dist = 20.0f;
    
    /* Chance baseada na distância - MENOR chance para atirar menos */
    if (IA_Random() < (int)(dist * 20)) { /* Aumentado de 12 para 20 para dificultar o tiro */
        return false;
    }
    
    return true;
}

/* ========== Movimento do Inimigo ========== */

bool P_Move(Inimigo* actor, Jogo* jogo) {
    /* CRITICAL FIX: Bounds check for movedir to prevent array overrun */
    if (actor->movedir == DI_NODIR || actor->movedir < 0 || actor->movedir > 7) {
        return false;
    }
    
    MobjInfo* info = &mobjinfo[actor->tipo];
    float speed = info->velocidade * 0.03f * jogo->delta_time;
    
    float tryx = actor->posicao.x + speed * velocidade_x[actor->movedir];
    float tryy = actor->posicao.y + speed * velocidade_y[actor->movedir];
    
    /* Verificar colisão com mapa */
    if (mapa_verificar_colisao(jogo->mapa_atual, tryx, tryy, 0.3f)) {
        /* Bloqueado */
        if (info->flags & MF_FLOAT) {
            /* Entidades flutuantes podem tentar subir/descer */
            return true;
        }
        return false;
    }
    
    /* Movimento válido */
    actor->posicao.x = tryx;
    actor->posicao.y = tryy;
    
    return true;
}

bool P_TryWalk(Inimigo* actor, Jogo* jogo) {
    if (!P_Move(actor, jogo)) {
        return false;
    }
    actor->movecount = IA_Random() & 15;
    return true;
}

/* ========== Escolha de Nova Direção (P_NewChaseDir do Heretic) ========== */

void P_NewChaseDir(Inimigo* actor, Jogo* jogo) {
    float deltax, deltay;
    dirtype_t d[3];
    dirtype_t tdir, olddir, turnaround;
    
    olddir = actor->movedir;
    turnaround = direcao_oposta[olddir];
    
    deltax = jogo->jogador.posicao.x - actor->posicao.x;
    deltay = jogo->jogador.posicao.y - actor->posicao.y;
    
    if (deltax > 0.3f)
        d[1] = DI_EAST;
    else if (deltax < -0.3f)
        d[1] = DI_WEST;
    else
        d[1] = DI_NODIR;
    
    if (deltay < -0.3f)
        d[2] = DI_SOUTH;
    else if (deltay > 0.3f)
        d[2] = DI_NORTH;
    else
        d[2] = DI_NODIR;
    
    /* Tentar rota direta (diagonal) */
    if (d[1] != DI_NODIR && d[2] != DI_NODIR) {
        actor->movedir = diagonais[((deltay < 0) << 1) + (deltax > 0)];
        if (actor->movedir != turnaround && P_TryWalk(actor, jogo))
            return;
    }
    
    /* Randomizar ordem de tentativa */
    if (IA_Random() > 200 || fabsf(deltay) > fabsf(deltax)) {
        tdir = d[1];
        d[1] = d[2];
        d[2] = tdir;
    }
    
    if (d[1] == turnaround)
        d[1] = DI_NODIR;
    if (d[2] == turnaround)
        d[2] = DI_NODIR;
    
    if (d[1] != DI_NODIR) {
        actor->movedir = d[1];
        if (P_TryWalk(actor, jogo))
            return;
    }
    
    if (d[2] != DI_NODIR) {
        actor->movedir = d[2];
        if (P_TryWalk(actor, jogo))
            return;
    }
    
    /* Tentar direção antiga */
    if (olddir != DI_NODIR) {
        actor->movedir = olddir;
        if (P_TryWalk(actor, jogo))
            return;
    }
    
    /* Buscar qualquer direção válida */
    if (IA_Random() & 1) {
        for (tdir = DI_EAST; tdir <= DI_SOUTHEAST; tdir++) {
            if (tdir != turnaround) {
                actor->movedir = tdir;
                if (P_TryWalk(actor, jogo))
                    return;
            }
        }
    } else {
        for (tdir = DI_SOUTHEAST; tdir >= DI_EAST; tdir--) {
            if (tdir != turnaround) {
                actor->movedir = tdir;
                if (P_TryWalk(actor, jogo))
                    return;
            }
        }
    }
    
    if (turnaround != DI_NODIR) {
        actor->movedir = turnaround;
        if (P_TryWalk(actor, jogo))
            return;
    }
    
    actor->movedir = DI_NODIR;  /* Sem saída */
}

/* ========== Procurar Jogador (P_LookForPlayers do Heretic) ========== */

bool P_LookForPlayers(Inimigo* actor, Jogo* jogo, bool allaround) {
    if (jogo->jogador.vida <= 0) {
        return false;
    }
    
    if (!P_CheckSight(actor, jogo->jogador.posicao, jogo)) {
        return false;
    }
    
    if (!allaround) {
        /* Verificar se jogador está no campo de visão (180 graus) */
        float angulo_para_jogador = IA_AnguloParaAlvo(actor, jogo->jogador.posicao);
        float diff = angulo_para_jogador - actor->angulo;
        
        /* Normalizar para -PI a PI */
        while (diff > PI) diff -= 2 * PI;
        while (diff < -PI) diff += 2 * PI;
        
        if (fabsf(diff) > PI / 2) {
            /* Jogador está atrás */
            float dist = IA_DistanciaParaAlvo(actor, jogo->jogador.posicao);
            if (dist > mobjinfo[actor->tipo].distancia_melee) {
                return false;
            }
        }
    }
    
    /* Jogador invisível? (para implementação futura) */
    
    return true;
}

/* ========== Comportamentos Principais ========== */

void A_Look(Inimigo* actor, Jogo* jogo) {
    actor->threshold = 0;
    
    if (P_LookForPlayers(actor, jogo, false)) {
        /* Encontrou alvo */
        actor->estado = ENTIDADE_ANDANDO;
        /* Som de alerta poderia ir aqui */
    }
}

void A_FaceTarget(Inimigo* actor, Jogo* jogo) {
    actor->flags &= ~MF_AMBUSH;
    actor->angulo = IA_AnguloParaAlvo(actor, jogo->jogador.posicao);
    
    /* Adicionar imprecisão se jogador for invisível (implementação futura) */
}

void A_Chase(Inimigo* actor, Jogo* jogo) {
    MobjInfo* info = &mobjinfo[actor->tipo];
    
    if (actor->reactiontime > 0) {
        actor->reactiontime--;
    }
    
    /* Reduzir threshold */
    if (actor->threshold > 0) {
        actor->threshold--;
    }
    
    /* Virar em direção ao movimento */
    if (actor->movedir < 8) {
        actor->angulo = actor->movedir * (PI / 4);
    }
    
    /* Verificar se jogador ainda é válido */
    if (jogo->jogador.vida <= 0 || !jogo->jogador.vivo) {
        actor->estado = ENTIDADE_IDLE;
        return;
    }
    
    /* Não atacar duas vezes seguidas */
    if (actor->flags & MF_JUSTATTACKED) {
        actor->flags &= ~MF_JUSTATTACKED;
        P_NewChaseDir(actor, jogo);
        return;
    }
    
    /* Verificar ataque melee */
    if (info->dano_melee > 0 && P_CheckMeleeRange(actor, jogo)) {
        actor->estado = ENTIDADE_ATACANDO;
        return;
    }
    
    /* Verificar ataque à distância */
    if (info->dano_missile > 0 && actor->movecount <= 0) {
        if (P_CheckMissileRange(actor, jogo)) {
            actor->estado = ENTIDADE_ATACANDO;
            actor->flags |= MF_JUSTATTACKED;
            return;
        }
    }
    
    /* Perseguir */
    if (--actor->movecount < 0 || !P_Move(actor, jogo)) {
        P_NewChaseDir(actor, jogo);
    }
}

void A_Pain(Inimigo* actor, Jogo* jogo) {
    /* Reação à dor - pode emitir som aqui */
    actor->estado = ENTIDADE_DANO;
    actor->tempo_ultimo_ataque = jogo->tempo_total + 0.3f;  /* Stun breve */
}

void A_MeleeAttack(Inimigo* actor, Jogo* jogo) {
    MobjInfo* info = &mobjinfo[actor->tipo];
    
    if (!P_CheckMeleeRange(actor, jogo)) {
        return;
    }
    
    A_FaceTarget(actor, jogo);
    
    /* Aplicar dano ao jogador */
    int dano = info->dano_melee + (IA_Random() % 8);  /* HITDICE-like */
    /* GOD MODE: Dano desativado */
    (void)dano;
    /* 
    jogo->jogador.vida -= dano;
    
    if (jogo->jogador.vida <= 0) {
        jogo->jogador.vivo = false;
        jogo->estado = ESTADO_MORTO;
    }
    */
}

void A_MissileAttack(Inimigo* actor, Jogo* jogo) {
    MobjInfo* info = &mobjinfo[actor->tipo];
    
    if (info->dano_missile <= 0) {
        return;
    }
    
    A_FaceTarget(actor, jogo);
    
    /* Criar projétil do inimigo */
    if (jogo->num_projeteis < MAX_PROJETEIS) {
        Projetil* p = &jogo->projeteis[jogo->num_projeteis];
        p->posicao = actor->posicao;
        p->direcao.x = cosf(actor->angulo);
        p->direcao.y = sinf(actor->angulo);
        p->velocidade = 6.0f;
        p->dano = info->dano_missile;
        p->ativo = true;
        p->do_jogador = false;
        jogo->num_projeteis++;
    }
}

/* ========== Sistema de Alerta ========== */

void P_NoiseAlert(Jogo* jogo, Vetor2D origem, float raio) {
    for (int i = 0; i < jogo->num_inimigos; i++) {
        Inimigo* ini = &jogo->inimigos[i];
        if (!ini->vivo || !ini->ativo) continue;
        
        float dist = IA_DistanciaParaAlvo(ini, origem);
        if (dist < raio) {
            /* Alertar inimigo */
            if (ini->estado == ENTIDADE_IDLE) {
                ini->estado = ENTIDADE_ANDANDO;
            }
            ini->threshold = 10;  /* Manter perseguição por um tempo */
        }
    }
}

/* ========== Atualização Principal de IA ========== */

void IA_Atualizar(Inimigo* inimigo, Jogo* jogo, float delta_time) {
    if (!inimigo->vivo || !inimigo->ativo) return;
    (void)delta_time; /* Usado implicitamente em chamadas dependentes ou lógica futura */
    
    MobjInfo* info = &mobjinfo[inimigo->tipo];
    
    /* Copiar flags se não inicializados */
    if (inimigo->flags == 0) {
        inimigo->flags = info->flags;
    }
    
    float dist = IA_DistanciaParaAlvo(inimigo, jogo->jogador.posicao);
    
    switch (inimigo->estado) {
        case ENTIDADE_IDLE:
            /* Verificar distância de alerta */
            if (dist < info->distancia_alerta) {
                A_Look(inimigo, jogo);
            }
            break;
            
        case ENTIDADE_ANDANDO:
            A_Chase(inimigo, jogo);
            break;
            
        case ENTIDADE_ATACANDO:
            if (P_CheckMeleeRange(inimigo, jogo)) {
                A_MeleeAttack(inimigo, jogo);
                inimigo->reactiontime = info->reactiontime; /* Resetar tempo de reação */
            } else if (info->dano_missile > 0) {
                A_MissileAttack(inimigo, jogo);
                inimigo->reactiontime = info->reactiontime * 3; /* Resetar com penalidade maior após atirar */
            }
            /* Voltar a perseguir após atacar */
            inimigo->tempo_ultimo_ataque = jogo->tempo_total;
            inimigo->estado = ENTIDADE_ANDANDO;
            break;
            
        case ENTIDADE_DANO:
            /* Esperar stun acabar */
            if (jogo->tempo_total > inimigo->tempo_ultimo_ataque) {
                inimigo->estado = ENTIDADE_ANDANDO;
            }
            break;
            
        case ENTIDADE_MORRENDO:
        case ENTIDADE_MORTO:
            /* Não fazer nada */
            break;
    }
}

/* ========== Inicialização ========== */

void IA_Inicializar(Jogo* jogo) {
    for (int i = 0; i < jogo->num_inimigos; i++) {
        Inimigo* ini = &jogo->inimigos[i];
        MobjInfo* info = &mobjinfo[ini->tipo];
        
        ini->vida = info->vida;
        ini->dano = info->dano_melee;
        ini->distancia_alerta = info->distancia_alerta;
        ini->distancia_ataque = info->distancia_melee;
        ini->reactiontime = info->reactiontime;
        ini->flags = info->flags;
        ini->movedir = DI_NODIR;
        ini->movecount = 0;
        ini->threshold = 0;
        ini->estado = ENTIDADE_IDLE;
    }
}
