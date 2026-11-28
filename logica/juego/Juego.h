#ifndef JUEGO_H
#define JUEGO_H

#include "Dificultad.h"
#include <QtGlobal>

class Nivel;

class Juego {
private:
    Nivel* nivelActual;
    Dificultad dificultad;
    short numeroNivelActual;

public:
    Juego();
    ~Juego();

    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

    void cambiarNivel(short numeroNivel);
    void actualizar(qreal dt);
    void setDificultad(short nivelDificultad);

    Nivel* obtenerNivel() const;
    short getNumeroNivelActual() const;
    const Dificultad& getDificultad() const;
};

#endif
