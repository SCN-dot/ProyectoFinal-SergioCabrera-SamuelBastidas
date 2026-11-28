#include "Nivel2.h"
#include "logica/Constantes.h"
#include "logica/entidades/Alimento.h"
#include "logica/entidades/BolaCadena.h"
#include "logica/entidades/CapitanRifles.h"
#include "logica/entidades/Kirby.h"
#include "logica/entidades/Mortero.h"
#include "logica/fisica/Viento.h"
#include <QRandomGenerator>
#include <QtMath>

Nivel2::Nivel2(const Dificultad& dificultad)
    : Nivel(Constantes::FONDO_NIVEL2),
      temporizador(120.0),
      dificultad(dificultad),
      capitan(nullptr),
      tiempoMortero(0.0),
      intervaloMortero(1.6 - 0.25 * dificultad.getNivel()),
      tiempoAlimento(0.0) {
    kirby = new Kirby(140.0, 280.0, 100);
    kirby->setModoCenital(true);

    capitan = new CapitanRifles(480.0, 270.0);
    enemigos.append(capitan);

    viento = new Viento(dificultad.getFuerzaViento(), 1.0,
                        9.0, dificultad.getTiempoAvisoViento(), 2.5);

    alimentos.append(new Alimento(820.0, 140.0, 25));
}

void Nivel2::generarMortero() {
    if (kirby == nullptr) {
        return;
    }

    QRandomGenerator* rng = QRandomGenerator::global();
    int cantidad = rng->bounded(2, 4);
    if (dificultad.getNivel() >= Constantes::DIFICULTAD_DIFICIL) {
        cantidad = 3;
    }
    const qreal aviso = 1.8 - 0.35 * dificultad.getNivel();

    for (int i = 0; i < cantidad; ++i) {
        qreal objetivoX = 0.0;
        qreal objetivoY = 0.0;

        if (i == 0) {
            qreal offsetX = rng->bounded(160) - 80;
            qreal offsetY = rng->bounded(160) - 80;
            objetivoX = kirby->getPosX() + kirby->getAncho() / 2.0 + offsetX;
            objetivoY = kirby->getPosY() + kirby->getAlto() / 2.0 + offsetY;
        } else {
            objetivoX = 70.0 + rng->bounded(static_cast<int>(Constantes::ANCHO_ESCENARIO - 140.0));
            objetivoY = 70.0 + rng->bounded(static_cast<int>(Constantes::ALTO_ESCENARIO - 140.0));
        }

        if (objetivoX < 50.0) {
            objetivoX = 50.0;
        } else if (objetivoX > Constantes::ANCHO_ESCENARIO - 50.0) {
            objetivoX = Constantes::ANCHO_ESCENARIO - 50.0;
        }

        if (objetivoY < 50.0) {
            objetivoY = 50.0;
        } else if (objetivoY > Constantes::ALTO_ESCENARIO - 50.0) {
            objetivoY = Constantes::ALTO_ESCENARIO - 50.0;
        }

        proyectiles.append(new Mortero(QPointF(objetivoX, objetivoY), aviso, 20));
    }
}

void Nivel2::actualizar(qreal dt) {
    if (victoria || derrota || dt < 0.0) {
        return;
    }

    temporizador.actualizar(dt);
    actualizarEntidades(dt);
    detectarColisiones();
    limpiarInactivos();

    if (kirby == nullptr || !kirby->estaActiva()) {
        derrota = true;
    } else if (temporizador.finalizo()) {
        victoria = true;
    }
}

void Nivel2::actualizarEntidades(qreal dt) {
    if (viento != nullptr) {
        viento->actualizar(dt);
        if (viento->estaActivo() && kirby != nullptr) {
            kirby->aplicarViento(viento);
        }
    }

    if (kirby != nullptr) {
        kirby->actualizar(dt);
    }

    for (int i = 0; i < enemigos.size(); ++i) {
        if (enemigos[i] != nullptr) {
            enemigos[i]->actualizar(dt);
        }
    }

    for (int i = 0; i < proyectiles.size(); ++i) {
        if (proyectiles[i] != nullptr) {
            proyectiles[i]->actualizar(dt);
        }
    }

    for (int i = 0; i < alimentos.size(); ++i) {
        if (alimentos[i] != nullptr) {
            alimentos[i]->actualizar(dt);
        }
    }

    tiempoMortero += dt;
    if (tiempoMortero >= intervaloMortero) {
        tiempoMortero = 0.0;
        generarMortero();
    }

    tiempoAlimento += dt;
    if (tiempoAlimento >= 15.0) {
        tiempoAlimento = 0.0;
        if (alimentos.size() < 2) {
            QRandomGenerator* rng = QRandomGenerator::global();
            qreal ax = 100.0 + rng->bounded(800);
            qreal ay = 100.0 + rng->bounded(400);
            alimentos.append(new Alimento(ax, ay, 25));
        }
    }
}

void Nivel2::detectarColisiones() {
    if (kirby == nullptr) {
        return;
    }

    if (capitan != nullptr && capitan->estaActiva()) {
        if (capitan->getBolaCadena()->golpea(kirby)) {
            if (!kirby->esInvulnerable()) {
                kirby->recibirDanio(18);
                emitirEvento(Constantes::SND_IMPACTO);
            }
        } else if (kirby->colisionaCon(capitan)) {
            if (!kirby->esInvulnerable()) {
                kirby->recibirDanio(12);
                emitirEvento(Constantes::SND_IMPACTO);
            }
        }
    }

    qreal kx = kirby->getPosX() + kirby->getAncho() / 2.0;
    qreal ky = kirby->getPosY() + kirby->getAlto() / 2.0;

    for (int i = 0; i < proyectiles.size(); ++i) {
        Mortero* m = dynamic_cast<Mortero*>(proyectiles[i]);
        if (m != nullptr && m->haExplotado()) {
            emitirEvento(Constantes::SND_MORTERO);
            QPointF centro = m->getPuntoImpacto();
            qreal dist = qHypot(kx - centro.x(), ky - centro.y());
            if (dist <= m->getRadioExplosion()) {
                kirby->recibirDanio(m->getDanio());
            }
        }
    }

    for (int i = 0; i < alimentos.size(); ++i) {
        Alimento* alim = alimentos[i];
        if (alim != nullptr && kirby->colisionaCon(alim)) {
            kirby->comer(alim);
            emitirEvento(Constantes::SND_COMER);
        }
    }
}

QList<const Entidad*> Nivel2::entidadesVisibles() const {
    QList<const Entidad*> lista = Nivel::entidadesVisibles();
    if (capitan != nullptr && capitan->estaActiva()) {
        lista.append(capitan->getBolaCadena());
    }
    return lista;
}

qreal Nivel2::getTiempoRestante() const {
    return temporizador.getTiempoRestante();
}

const CapitanRifles* Nivel2::getCapitan() const {
    return capitan;
}
