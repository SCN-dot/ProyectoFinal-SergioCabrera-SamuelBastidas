#ifndef NIVEL1_H
#define NIVEL1_H

#include "Nivel.h"
#include "Dificultad.h"
#include "logica/agente/MemoriaNivel.h"
#include "logica/entidades/Campana.h"
#include <QRectF>

class Escalon;
class Tronco;

class Nivel1 : public Nivel {
private:
    Campana campana;
    MemoriaNivel memoria;
    Dificultad dificultad;

    QList<Tronco*> troncos;
    QList<Escalon*> escalones;

    short vidaPuerta;
    short vidaPuertaMax;
    short totalEscalones;

    qreal tiempoTronco;
    qreal intervaloTronco;
    qreal tiempoAlimento;
    qreal tiempoRefuerzos;

    void generarTropas(bool incluirBarricada);
    void generarTronco();
    void construirSiguienteEscalon();
    void detectarColisionesProyectiles();
    void detectarColisionesTroncos();
    void detectarColisionesKirbyObjetos();

protected:
    void actualizarEntidades(qreal dt) override;
    void detectarColisiones() override;
    void limpiarInactivos() override;

public:
    explicit Nivel1(const Dificultad& dificultad = Dificultad(1));
    ~Nivel1() override;

    void actualizar(qreal dt) override;
    void activarAccionKirby() override;
    QList<const Entidad*> entidadesVisibles() const override;

    short getVidaPuerta() const override;
    short getVidaPuertaMax() const override;
    short getEscalonesConstruidos() const;
    short getTotalEscalones() const;
    bool estaEscaleraCompleta() const;
    QRectF getRectanguloEscalon(short indice) const;
    const Campana* getCampana() const override;
    const MemoriaNivel& getMemoria() const;
};

#endif
