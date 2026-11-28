#include "Nivel1.h"
#include "logica/Constantes.h"
#include "logica/entidades/Adoquin.h"
#include "logica/entidades/Alimento.h"
#include "logica/entidades/Barricada.h"
#include "logica/entidades/Escalon.h"
#include "logica/entidades/Kirby.h"
#include "logica/entidades/OficialPatriota.h"
#include "logica/entidades/Proyectil.h"
#include "logica/entidades/Soldado.h"
#include "logica/entidades/Tronco.h"
#include "logica/fisica/Viento.h"
#include <QtMath>

Nivel1::Nivel1(const Dificultad& dificultad)
    : Nivel(Constantes::FONDO_NIVEL1),
      campana(155.0, 175.0, 65.0, dificultad.getPeriodoCampana()),
      dificultad(dificultad),
      vidaPuerta(100),
      vidaPuertaMax(100),
      totalEscalones(Constantes::TOTAL_ESCALONES_NIVEL1),
      tiempoTronco(2.0),
      intervaloTronco(5.2),
      tiempoAlimento(0.0),
      tiempoRefuerzos(0.0) {
    kirby = new Kirby(190.0, Constantes::PISO_NIVEL1 - 40.0, 100);
    kirby->setPisoY(Constantes::PISO_NIVEL1);

    viento = new Viento(dificultad.getFuerzaViento(), -1.0,
                        7.0, dificultad.getTiempoAvisoViento(), 2.5);

    generarTropas(true);

    adoquines.append(new Adoquin(260.0, Constantes::PISO_NIVEL1 - 28.0));
    alimentos.append(new Alimento(125.0, Constantes::PISO_NIVEL1 - 26.0, 25));
}

Nivel1::~Nivel1() {
    for (int i = 0; i < troncos.size(); ++i) {
        delete troncos[i];
    }
    troncos.clear();

    for (int i = 0; i < escalones.size(); ++i) {
        delete escalones[i];
    }
    escalones.clear();
}

void Nivel1::generarTropas(bool incluirBarricada) {

    for (short i = 0; i < 2; ++i) {
        Soldado* s = new Soldado(940.0 + i * 75.0, Constantes::PISO_NIVEL1 - 48.0,
                                 3.2 - 0.3 * dificultad.getNivel());
        s->setPosicionObjetivo(580.0 + i * 70.0);
        enemigos.append(s);
    }

    OficialPatriota* oficial = new OficialPatriota(
        980.0,
        Constantes::PISO_NIVEL1 - 52.0,
        dificultad.getRecargaOficial(),
        dificultad.getUmbralFallosAgente());
    oficial->setPosicionObjetivo(780.0);
    enemigos.append(oficial);

    if (incluirBarricada && barricadas.isEmpty()) {
        barricadas.append(new Barricada(460.0, Constantes::PISO_NIVEL1 - 56.0, 1));
    }
}

void Nivel1::generarTronco() {

    qreal origenX = Constantes::ANCHO_ESCENARIO - 60.0;
    bool encontradoSoldado = false;

    for (int i = 0; i < enemigos.size(); ++i) {
        Soldado* s = dynamic_cast<Soldado*>(enemigos[i]);
        if (s != nullptr && s->estaActiva() && !s->estaAturdido()) {
            qreal candidatoX = s->getPosX() - 40.0;
            if (!encontradoSoldado || candidatoX < origenX) {
                origenX = candidatoX;
                encontradoSoldado = true;
            }
        }
    }

    if (origenX < 520.0) {
        origenX = 520.0;
    }

    troncos.append(new Tronco(origenX, 205.0, dificultad.getDanioTronco(), 260.0));
}

void Nivel1::construirSiguienteEscalon() {
    if (escalones.size() >= totalEscalones) {
        return;
    }

    short indice = static_cast<short>(escalones.size());
    QRectF rect = getRectanguloEscalon(indice);
    if (!rect.isValid()) {
        return;
    }

    escalones.append(new Escalon(rect.x(), rect.y(), rect.width(), rect.height(), indice));
}

void Nivel1::limpiarInactivos() {
    Nivel::limpiarInactivos();

    for (int i = troncos.size() - 1; i >= 0; --i) {
        if (troncos[i] == nullptr || !troncos[i]->estaActiva()) {
            delete troncos[i];
            troncos.removeAt(i);
        }
    }

    for (int i = escalones.size() - 1; i >= 0; --i) {
        if (escalones[i] == nullptr || !escalones[i]->estaActiva()) {
            delete escalones[i];
            escalones.removeAt(i);
        }
    }
}

void Nivel1::actualizar(qreal dt) {
    if (victoria || derrota || dt < 0.0) {
        return;
    }

    actualizarEntidades(dt);
    detectarColisiones();

    for (int i = 0; i < enemigos.size(); ++i) {
        OficialPatriota* oficial = dynamic_cast<OficialPatriota*>(enemigos[i]);
        if (oficial != nullptr) {
            oficial->evaluarDisparoPendiente(&memoria);
        }
    }

    limpiarInactivos();

    if (campana.estaCubriendoPuerta()) {
        victoria = true;
        return;
    }

    if (kirby == nullptr || !kirby->estaActiva() || vidaPuerta <= 0) {
        derrota = true;
        return;
    }

    if (enemigos.isEmpty() && !campana.estaSuelta()) {
        tiempoRefuerzos += dt;
        if (tiempoRefuerzos >= 3.0) {
            tiempoRefuerzos = 0.0;
            generarTropas(false);
        }
    } else {
        tiempoRefuerzos = 0.0;
    }
}

void Nivel1::actualizarEntidades(qreal dt) {
    if (viento != nullptr) {
        viento->actualizar(dt);
        if (viento->estaActivo() && kirby != nullptr) {
            kirby->aplicarViento(viento);
        }
    }

    if (kirby != nullptr) {
        kirby->actualizar(dt);

        QList<const Entidad*> plataformas;
        for (int i = 0; i < escalones.size(); ++i) {
            if (escalones[i] != nullptr && escalones[i]->estaActiva()) {
                plataformas.append(escalones[i]);
            }
        }
        kirby->resolverPlataformas(plataformas);
    }

    bool cubriaPuertaAntes = campana.estaCubriendoPuerta();
    campana.actualizar(dt);
    if (!cubriaPuertaAntes && campana.estaCubriendoPuerta()) {
        emitirEvento(Constantes::SND_CAMPANA);
    }

    for (int i = 0; i < enemigos.size(); ++i) {
        Enemigo* e = enemigos[i];
        if (e == nullptr || !e->estaActiva()) {
            continue;
        }
        e->actualizar(dt);

        if (campana.estaSuelta()) {
            continue;
        }

        Soldado* soldado = dynamic_cast<Soldado*>(e);
        if (soldado != nullptr) {
            Proyectil* p = soldado->intentarDisparar(dt);
            if (p != nullptr) {
                proyectiles.append(p);
            }
            continue;
        }

        OficialPatriota* oficial = dynamic_cast<OficialPatriota*>(e);
        if (oficial != nullptr) {
            Proyectil* p = oficial->actualizarIA(dt, kirby, &memoria);
            if (p != nullptr) {
                proyectiles.append(p);
            }
        }
    }

    for (int i = 0; i < proyectiles.size(); ++i) {
        if (proyectiles[i] != nullptr) {
            proyectiles[i]->actualizar(dt);
        }
    }
    for (int i = 0; i < troncos.size(); ++i) {
        if (troncos[i] != nullptr) {
            troncos[i]->actualizar(dt);
        }
    }
    for (int i = 0; i < escalones.size(); ++i) {
        if (escalones[i] != nullptr) {
            escalones[i]->actualizar(dt);
        }
    }
    for (int i = 0; i < barricadas.size(); ++i) {
        if (barricadas[i] != nullptr) {
            barricadas[i]->actualizar(dt);
        }
    }
    for (int i = 0; i < adoquines.size(); ++i) {
        if (adoquines[i] != nullptr) {
            adoquines[i]->actualizar(dt);
        }
    }
    for (int i = 0; i < alimentos.size(); ++i) {
        if (alimentos[i] != nullptr) {
            alimentos[i]->actualizar(dt);
        }
    }

    if (!campana.estaSuelta()) {
        tiempoTronco += dt;
        if (tiempoTronco >= intervaloTronco) {
            tiempoTronco = 0.0;
            generarTronco();
        }
    }

    if (alimentos.isEmpty()) {
        tiempoAlimento += dt;
        if (tiempoAlimento >= 18.0) {
            tiempoAlimento = 0.0;
            alimentos.append(new Alimento(125.0, Constantes::PISO_NIVEL1 - 26.0, 25));
        }
    } else {
        tiempoAlimento = 0.0;
    }
}

void Nivel1::detectarColisiones() {
    if (kirby == nullptr) {
        return;
    }

    detectarColisionesProyectiles();
    detectarColisionesTroncos();
    detectarColisionesKirbyObjetos();
}

void Nivel1::detectarColisionesProyectiles() {
    for (int i = 0; i < proyectiles.size(); ++i) {
        Proyectil* p = proyectiles[i];
        if (p == nullptr || !p->estaActiva()) {
            continue;
        }

        if (campana.detiene(p)) {
            p->setActiva(false);
            emitirEvento(Constantes::SND_CAMPANA);
            continue;
        }

        bool chocoBarricada = false;
        for (int j = 0; j < barricadas.size(); ++j) {
            if (barricadas[j] != nullptr && p->colisionaCon(barricadas[j])) {
                p->setActiva(false);
                emitirEvento(Constantes::SND_IMPACTO);
                chocoBarricada = true;
                break;
            }
        }
        if (chocoBarricada) {
            continue;
        }

        if (p->colisionaCon(kirby)) {
            kirby->recibirImpacto(p);
            p->marcarAciertoKirby();
            emitirEvento(Constantes::SND_IMPACTO);
            continue;
        }

        if (p->getPosX() <= Constantes::POS_PUERTA_NIVEL1 &&
            p->getPosY() <= Constantes::PISO_NIVEL1) {
            if (!campana.estaSuelta()) {
                vidaPuerta -= p->getDanio();
                if (vidaPuerta < 0) {
                    vidaPuerta = 0;
                }
                emitirEvento(Constantes::SND_PUERTA);
            }
            p->setActiva(false);
        }
    }
}

void Nivel1::detectarColisionesTroncos() {
    for (int i = 0; i < troncos.size(); ++i) {
        Tronco* t = troncos[i];
        if (t == nullptr || !t->estaActiva()) {
            continue;
        }

        if (t->colisionaCon(kirby)) {
            if (kirby->estaEnRoca()) {
                t->setActiva(false);
                construirSiguienteEscalon();
                emitirEvento(Constantes::SND_ADOQUIN);
            } else {
                kirby->recibirImpacto(t);
                t->setActiva(false);
                emitirEvento(Constantes::SND_IMPACTO);
            }
            continue;
        }

        if (t->getPosX() <= Constantes::POS_PUERTA_NIVEL1) {
            if (!campana.estaSuelta()) {
                vidaPuerta -= t->getDanioPuerta();
                if (vidaPuerta < 0) {
                    vidaPuerta = 0;
                }
                emitirEvento(Constantes::SND_PUERTA);
            }
            t->setActiva(false);
        }
    }
}

void Nivel1::detectarColisionesKirbyObjetos() {
    if (!campana.estaSuelta() &&
        (estaEscaleraCompleta() || kirby->estaEnRoca()) &&
        kirby->colisionaCon(&campana)) {
        campana.soltar();
        emitirEvento(Constantes::SND_CAMPANA);
    }

    for (int i = 0; i < adoquines.size(); ++i) {
        Adoquin* adq = adoquines[i];
        if (adq != nullptr && kirby->colisionaCon(adq)) {
            kirby->absorberAdoquin(adq);
            emitirEvento(Constantes::SND_ADOQUIN);
        }
    }

    for (int i = 0; i < alimentos.size(); ++i) {
        Alimento* alim = alimentos[i];
        if (alim != nullptr && kirby->colisionaCon(alim)) {
            kirby->comer(alim);
            emitirEvento(Constantes::SND_COMER);
        }
    }

    if (kirby->estaEnRoca()) {
        for (int i = 0; i < barricadas.size(); ++i) {
            Barricada* bar = barricadas[i];
            if (bar != nullptr && kirby->colisionaCon(bar)) {
                bar->recibirImpactoRoca();
                emitirEvento(Constantes::SND_IMPACTO);
            }
        }
    }

    for (int i = 0; i < enemigos.size(); ++i) {
        Enemigo* e = enemigos[i];
        if (e == nullptr || !e->estaActiva() || e->estaAturdido()) {
            continue;
        }
        if (kirby->colisionaCon(e)) {
            if (kirby->estaEnRoca()) {
                e->aturdir();
                emitirEvento(Constantes::SND_IMPACTO);
            } else {
                const qreal piesKirby = kirby->getPosY() + kirby->getAlto();
                if (kirby->getVelY() > 0.0 && piesKirby <= e->getPosY() + e->getAlto() * 0.55) {
                    e->aturdir();
                    kirby->rebotar();
                    emitirEvento(Constantes::SND_IMPACTO);
                    const qreal xAdoquin = 130.0 + (adoquines.size() % 3) * 35.0;
                    adoquines.append(new Adoquin(xAdoquin, Constantes::PISO_NIVEL1 - 28.0));
                }
            }
        }
    }
}

void Nivel1::activarAccionKirby() {
    if (kirby == nullptr || !kirby->estaActiva()) {
        return;
    }

    if (kirby->estaEnGlobo()) {
        kirby->desinflarGlobo();
        return;
    }

    qreal kx = kirby->getPosX() + kirby->getAncho() / 2.0;
    qreal ky = kirby->getPosY() + kirby->getAlto() / 2.0;
    for (int i = 0; i < adoquines.size(); ++i) {
        Adoquin* adq = adoquines[i];
        if (adq != nullptr && adq->estaActiva()) {
            qreal ax = adq->getPosX() + adq->getAncho() / 2.0;
            qreal ay = adq->getPosY() + adq->getAlto() / 2.0;
            if (qHypot(kx - ax, ky - ay) <= 95.0) {
                kirby->absorberAdoquin(adq);
                emitirEvento(Constantes::SND_ADOQUIN);
                return;
            }
        }
    }
}

QList<const Entidad*> Nivel1::entidadesVisibles() const {
    QList<const Entidad*> lista;

    for (int i = 0; i < escalones.size(); ++i) {
        if (escalones[i] != nullptr && escalones[i]->estaActiva()) {
            lista.append(escalones[i]);
        }
    }
    lista.append(&campana);

    QList<const Entidad*> base = Nivel::entidadesVisibles();
    for (int i = 0; i < base.size(); ++i) {
        lista.append(base[i]);
    }

    for (int i = 0; i < troncos.size(); ++i) {
        if (troncos[i] != nullptr && troncos[i]->estaActiva()) {
            lista.append(troncos[i]);
        }
    }

    return lista;
}

short Nivel1::getVidaPuerta() const { return vidaPuerta; }
short Nivel1::getVidaPuertaMax() const { return vidaPuertaMax; }
short Nivel1::getEscalonesConstruidos() const { return static_cast<short>(escalones.size()); }
short Nivel1::getTotalEscalones() const { return totalEscalones; }
bool Nivel1::estaEscaleraCompleta() const { return escalones.size() >= totalEscalones; }

QRectF Nivel1::getRectanguloEscalon(short indice) const {
    if (indice < 0 || indice >= totalEscalones) {
        return QRectF();
    }

    constexpr qreal posXColumna = 180.0;
    constexpr qreal anchoBloque = 72.0;
    static const qreal posYEscalones[5] = { 484.0, 421.0, 358.0, 295.0, 232.0 };
    static const qreal altosEscalones[5] = { 64.0, 63.0, 63.0, 63.0, 63.0 };
    return QRectF(posXColumna, posYEscalones[indice],
                  anchoBloque, altosEscalones[indice]);
}

const Campana* Nivel1::getCampana() const { return &campana; }
const MemoriaNivel& Nivel1::getMemoria() const { return memoria; }
