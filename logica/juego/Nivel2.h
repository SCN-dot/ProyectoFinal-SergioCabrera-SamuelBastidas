#ifndef NIVEL2_H
#define NIVEL2_H

#include "Nivel.h"
#include "Dificultad.h"
#include "Temporizador.h"

class CapitanRifles;

class Nivel2 : public Nivel {
private:
    Temporizador temporizador;
    Dificultad dificultad;
    CapitanRifles* capitan;

    qreal tiempoMortero;
    qreal intervaloMortero;
    qreal tiempoAlimento;

    void generarMortero();

protected:
    void actualizarEntidades(qreal dt) override;
    void detectarColisiones() override;

public:
    explicit Nivel2(const Dificultad& dificultad = Dificultad(1));

    void actualizar(qreal dt) override;
    QList<const Entidad*> entidadesVisibles() const override;

    qreal getTiempoRestante() const override;
    const CapitanRifles* getCapitan() const override;
};

#endif
