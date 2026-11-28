#ifndef CONSTANTES_H
#define CONSTANTES_H

namespace Constantes {

constexpr double ANCHO_ESCENARIO = 1000.0;
constexpr double ALTO_ESCENARIO = 600.0;
constexpr double PISO_NIVEL1 = 548.0;
constexpr double GRAVEDAD_BASE = 980.0;
constexpr double POS_PUERTA_NIVEL1 = 65.0;

constexpr short TOTAL_ESCALONES_NIVEL1 = 5;

constexpr short ESTADO_SUELO = 0;
constexpr short ESTADO_SALTANDO = 1;
constexpr short ESTADO_GLOBO = 2;
constexpr short ESTADO_ROCA = 3;

constexpr short TIRO_BAJO = 0;
constexpr short TIRO_ELEVADO = 1;
constexpr short TIRO_PREVENTIVO = 2;

constexpr short PROY_ESTANDAR = 0;
constexpr short PROY_RAPIDO_LIGERO = 1;
constexpr short PROY_PESADO_ROCA = 2;
constexpr double FACTOR_GRAVEDAD_PESADO = 0.50;

constexpr short NUM_ESTADOS = 4;
constexpr short NUM_TIROS = 3;
constexpr short TAMANIO_MEMORIA = NUM_TIROS * NUM_ESTADOS;

constexpr short DIFICULTAD_FACIL = 0;
constexpr short DIFICULTAD_NORMAL = 1;
constexpr short DIFICULTAD_DIFICIL = 2;

enum FondoID : short {
    FONDO_NIVEL1 = 0,
    FONDO_NIVEL2 = 1,
    FONDO_MENU = 2
};

enum SpriteID : short {
    SPR_NINGUNO = -1,
    SPR_KIRBY_REPOSO = 0,
    SPR_KIRBY_CAMINANDO,
    SPR_KIRBY_SALTANDO,
    SPR_KIRBY_GLOBO,
    SPR_KIRBY_ROCA,
    SPR_SOLDADO,
    SPR_OFICIAL_PATRIOTA,
    SPR_CAPITAN_RIFLES,
    SPR_PROYECTIL,
    SPR_MORTERO,
    SPR_CAMPANA,
    SPR_BOLA_CADENA,
    SPR_BARRICADA,
    SPR_ADOQUIN,
    SPR_ALIMENTO,
    SPR_TOTAL
};

enum SonidoID : short {
    SND_IMPACTO = 0,
    SND_CAMPANA,
    SND_ADOQUIN,
    SND_COMER,
    SND_PUERTA,
    SND_MORTERO,
    SND_TOTAL
};

}

using Constantes::ESTADO_SUELO;
using Constantes::ESTADO_SALTANDO;
using Constantes::ESTADO_GLOBO;
using Constantes::ESTADO_ROCA;

using Constantes::TIRO_BAJO;
using Constantes::TIRO_ELEVADO;
using Constantes::TIRO_PREVENTIVO;

using Constantes::PROY_ESTANDAR;
using Constantes::PROY_RAPIDO_LIGERO;
using Constantes::PROY_PESADO_ROCA;

using Constantes::NUM_ESTADOS;
using Constantes::NUM_TIROS;

using Constantes::SpriteID;
using Constantes::SonidoID;
using Constantes::FondoID;

#endif
