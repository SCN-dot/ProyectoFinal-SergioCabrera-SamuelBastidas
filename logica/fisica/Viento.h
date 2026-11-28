#ifndef VIENTO_H
#define VIENTO_H

#include <QtGlobal>

class Viento {
private:
    qreal fuerza;
    qreal direccion;
    qreal periodoRafaga;
    qreal tiempoAviso;
    qreal duracionRafaga;
    qreal tiempoCiclo;
    bool enAviso;
    bool activo;

public:
    Viento(qreal fuerza = 150.0, qreal direccion = -1.0,
           qreal periodoRafaga = 8.0, qreal tiempoAviso = 1.5,
           qreal duracionRafaga = 2.5);

    void actualizar(qreal dt);
    qreal calcularFuerza(qreal t) const;
    bool hayAviso() const;
    bool estaActivo() const;

    void setFuerza(qreal fuerza);
    void setDireccion(qreal direccion);
    void setPeriodoRafaga(qreal periodo);
    void setTiempoAviso(qreal tiempo);

    qreal getFuerza() const;
    qreal getDireccion() const;
    qreal getPeriodoRafaga() const;
    qreal getTiempoAviso() const;
};

#endif
