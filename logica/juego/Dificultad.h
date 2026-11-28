#ifndef DIFICULTAD_H
#define DIFICULTAD_H

#include <QtGlobal>

class Dificultad {
private:
    short nivel;
    short umbralFallosAgente;
    qreal recargaOficial;
    qreal fuerzaViento;
    qreal tiempoAvisoViento;
    qreal periodoCampana;
    short danioTronco;

    void aplicarParametros();

public:
    explicit Dificultad(short nivel = 1);

    void setNivel(short nivel);

    short getNivel() const;
    short getUmbralFallosAgente() const;
    qreal getRecargaOficial() const;
    qreal getFuerzaViento() const;
    qreal getTiempoAvisoViento() const;
    qreal getPeriodoCampana() const;
    short getDanioTronco() const;
};

#endif
