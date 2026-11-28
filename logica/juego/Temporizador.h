#ifndef TEMPORIZADOR_H
#define TEMPORIZADOR_H

#include <QtGlobal>

class Temporizador {
private:
    qreal tiempoTotal;
    qreal tiempoRestante;

public:
    explicit Temporizador(qreal duracionSegundos = 120.0);

    void actualizar(qreal dt);
    bool finalizo() const;
    void reiniciar(qreal duracionSegundos);

    qreal getTiempoRestante() const;
    qreal getTiempoTotal() const;
};

#endif
