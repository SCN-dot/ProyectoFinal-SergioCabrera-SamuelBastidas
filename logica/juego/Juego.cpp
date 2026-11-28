#include "Juego.h"
#include "Nivel.h"
#include "Nivel1.h"
#include "Nivel2.h"
#include <stdexcept>

Juego::Juego()
    : nivelActual(nullptr),
      dificultad(1),
      numeroNivelActual(0) {
}

Juego::~Juego() {
    delete nivelActual;
    nivelActual = nullptr;
}

void Juego::cambiarNivel(short numeroNivel) {
    if (numeroNivel != 1 && numeroNivel != 2) {
        throw std::invalid_argument("Número de nivel inválido. Solo existen Nivel 1 y Nivel 2.");
    }

    delete nivelActual;
    nivelActual = nullptr;

    numeroNivelActual = numeroNivel;
    if (numeroNivel == 1) {
        nivelActual = new Nivel1(dificultad);
    } else {
        nivelActual = new Nivel2(dificultad);
    }
}

void Juego::actualizar(qreal dt) {
    if (nivelActual != nullptr) {
        nivelActual->actualizar(dt);
    }
}

void Juego::setDificultad(short nivelDificultad) {
    dificultad.setNivel(nivelDificultad);
}

Nivel* Juego::obtenerNivel() const {
    return nivelActual;
}

short Juego::getNumeroNivelActual() const {
    return numeroNivelActual;
}

const Dificultad& Juego::getDificultad() const {
    return dificultad;
}
