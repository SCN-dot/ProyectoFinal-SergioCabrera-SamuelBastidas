#include "Dificultad.h"
#include "logica/Constantes.h"
#include <stdexcept>

Dificultad::Dificultad(short nivel)
    : nivel(Constantes::DIFICULTAD_NORMAL),
      umbralFallosAgente(4),
      recargaOficial(2.5),
      fuerzaViento(150.0),
      tiempoAvisoViento(1.5),
      periodoCampana(2.0),
      danioTronco(35) {
    setNivel(nivel);
}

void Dificultad::setNivel(short nivel) {
    if (nivel < Constantes::DIFICULTAD_FACIL || nivel > Constantes::DIFICULTAD_DIFICIL) {
        throw std::invalid_argument("El nivel de dificultad debe estar entre 0 (Fácil) y 2 (Difícil).");
    }
    this->nivel = nivel;
    aplicarParametros();
}

void Dificultad::aplicarParametros() {
    switch (nivel) {
    case Constantes::DIFICULTAD_FACIL:
        umbralFallosAgente = 6;
        recargaOficial = 3.5;
        fuerzaViento = 80.0;
        tiempoAvisoViento = 2.5;
        periodoCampana = 3.0;
        danioTronco = 30;
        break;
    case Constantes::DIFICULTAD_DIFICIL:
        umbralFallosAgente = 2;
        recargaOficial = 1.8;
        fuerzaViento = 250.0;
        tiempoAvisoViento = 0.8;
        periodoCampana = 1.2;
        danioTronco = 45;
        break;
    case Constantes::DIFICULTAD_NORMAL:
    default:
        umbralFallosAgente = 4;
        recargaOficial = 2.5;
        fuerzaViento = 150.0;
        tiempoAvisoViento = 1.5;
        periodoCampana = 2.0;
        danioTronco = 35;
        break;
    }
}

short Dificultad::getNivel() const { return nivel; }
short Dificultad::getUmbralFallosAgente() const { return umbralFallosAgente; }
qreal Dificultad::getRecargaOficial() const { return recargaOficial; }
qreal Dificultad::getFuerzaViento() const { return fuerzaViento; }
qreal Dificultad::getTiempoAvisoViento() const { return tiempoAvisoViento; }
qreal Dificultad::getPeriodoCampana() const { return periodoCampana; }
short Dificultad::getDanioTronco() const { return danioTronco; }
