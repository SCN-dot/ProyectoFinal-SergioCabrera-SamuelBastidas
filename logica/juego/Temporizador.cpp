#include "Temporizador.h"
#include <stdexcept>

Temporizador::Temporizador(qreal duracionSegundos)
    : tiempoTotal(0.0), tiempoRestante(0.0) {
    reiniciar(duracionSegundos);
}

void Temporizador::actualizar(qreal dt) {
    if (dt < 0.0 || tiempoRestante <= 0.0) {
        return;
    }
    tiempoRestante -= dt;
    if (tiempoRestante < 0.0) {
        tiempoRestante = 0.0;
    }
}

bool Temporizador::finalizo() const {
    return tiempoRestante <= 0.0;
}

void Temporizador::reiniciar(qreal duracionSegundos) {
    if (duracionSegundos <= 0.0) {
        throw std::invalid_argument("La duración del temporizador debe ser mayor que cero.");
    }
    tiempoTotal = duracionSegundos;
    tiempoRestante = duracionSegundos;
}

qreal Temporizador::getTiempoRestante() const {
    return tiempoRestante;
}

qreal Temporizador::getTiempoTotal() const {
    return tiempoTotal;
}
