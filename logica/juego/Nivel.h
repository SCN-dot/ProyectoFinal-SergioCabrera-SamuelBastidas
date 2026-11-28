#ifndef NIVEL_H
#define NIVEL_H

#include <QList>
#include <QtGlobal>

class Entidad;
class Kirby;
class Enemigo;
class Proyectil;
class Barricada;
class Adoquin;
class Alimento;
class Viento;
class Campana;
class CapitanRifles;

class Nivel {
protected:
    Kirby* kirby;
    Viento* viento;

    QList<Enemigo*> enemigos;
    QList<Proyectil*> proyectiles;
    QList<Barricada*> barricadas;
    QList<Adoquin*> adoquines;
    QList<Alimento*> alimentos;

    QList<short> eventosPendientes;
    short idFondo;
    bool victoria;
    bool derrota;

    void emitirEvento(short sonidoId);
    virtual void actualizarEntidades(qreal dt) = 0;
    virtual void detectarColisiones() = 0;
    virtual void limpiarInactivos();

public:
    explicit Nivel(short idFondo = 0);
    virtual ~Nivel();

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;

    virtual void actualizar(qreal dt) = 0;
    virtual void activarAccionKirby();

    virtual QList<const Entidad*> entidadesVisibles() const;
    QList<short> tomarEventos();

    Kirby* getKirby() const;
    const Viento* getViento() const;
    short getIdFondo() const;
    bool haGanado() const;
    bool haPerdido() const;

    virtual short getVidaPuerta() const;
    virtual short getVidaPuertaMax() const;
    virtual qreal getTiempoRestante() const;
    virtual const Campana* getCampana() const;
    virtual const CapitanRifles* getCapitan() const;
};

#endif
