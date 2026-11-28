#include "Nivel.h"
#include "logica/entidades/Adoquin.h"
#include "logica/entidades/Alimento.h"
#include "logica/entidades/Barricada.h"
#include "logica/entidades/Enemigo.h"
#include "logica/entidades/Entidad.h"
#include "logica/entidades/Kirby.h"
#include "logica/entidades/Proyectil.h"
#include "logica/fisica/Viento.h"

Nivel::Nivel(short idFondo)
    : kirby(nullptr),
      viento(nullptr),
      idFondo(idFondo),
      victoria(false),
      derrota(false) {
}

Nivel::~Nivel() {
    delete kirby;
    kirby = nullptr;

    delete viento;
    viento = nullptr;

    for (int i = 0; i < enemigos.size(); ++i) {
        delete enemigos[i];
    }
    enemigos.clear();

    for (int i = 0; i < proyectiles.size(); ++i) {
        delete proyectiles[i];
    }
    proyectiles.clear();

    for (int i = 0; i < barricadas.size(); ++i) {
        delete barricadas[i];
    }
    barricadas.clear();

    for (int i = 0; i < adoquines.size(); ++i) {
        delete adoquines[i];
    }
    adoquines.clear();

    for (int i = 0; i < alimentos.size(); ++i) {
        delete alimentos[i];
    }
    alimentos.clear();
}

void Nivel::emitirEvento(short sonidoId) {
    eventosPendientes.append(sonidoId);
}

void Nivel::limpiarInactivos() {
    for (int i = enemigos.size() - 1; i >= 0; --i) {
        if (enemigos[i] == nullptr || !enemigos[i]->estaActiva()) {
            delete enemigos[i];
            enemigos.removeAt(i);
        }
    }

    for (int i = proyectiles.size() - 1; i >= 0; --i) {
        if (proyectiles[i] == nullptr || !proyectiles[i]->estaActiva()) {
            delete proyectiles[i];
            proyectiles.removeAt(i);
        }
    }

    for (int i = barricadas.size() - 1; i >= 0; --i) {
        if (barricadas[i] == nullptr || !barricadas[i]->estaActiva()) {
            delete barricadas[i];
            barricadas.removeAt(i);
        }
    }

    for (int i = adoquines.size() - 1; i >= 0; --i) {
        if (adoquines[i] == nullptr || !adoquines[i]->estaActiva()) {
            delete adoquines[i];
            adoquines.removeAt(i);
        }
    }

    for (int i = alimentos.size() - 1; i >= 0; --i) {
        if (alimentos[i] == nullptr || !alimentos[i]->estaActiva()) {
            delete alimentos[i];
            alimentos.removeAt(i);
        }
    }
}

QList<const Entidad*> Nivel::entidadesVisibles() const {
    QList<const Entidad*> lista;

    for (int i = 0; i < barricadas.size(); ++i) {
        if (barricadas[i] != nullptr && barricadas[i]->estaActiva()) {
            lista.append(barricadas[i]);
        }
    }
    for (int i = 0; i < adoquines.size(); ++i) {
        if (adoquines[i] != nullptr && adoquines[i]->estaActiva()) {
            lista.append(adoquines[i]);
        }
    }
    for (int i = 0; i < alimentos.size(); ++i) {
        if (alimentos[i] != nullptr && alimentos[i]->estaActiva()) {
            lista.append(alimentos[i]);
        }
    }
    for (int i = 0; i < enemigos.size(); ++i) {
        if (enemigos[i] != nullptr && enemigos[i]->estaActiva()) {
            lista.append(enemigos[i]);
        }
    }
    for (int i = 0; i < proyectiles.size(); ++i) {
        if (proyectiles[i] != nullptr && proyectiles[i]->estaActiva()) {
            lista.append(proyectiles[i]);
        }
    }
    if (kirby != nullptr && kirby->estaActiva()) {
        lista.append(kirby);
    }

    return lista;
}

QList<short> Nivel::tomarEventos() {
    QList<short> copia = eventosPendientes;
    eventosPendientes.clear();
    return copia;
}

void Nivel::activarAccionKirby() {
    if (kirby != nullptr && kirby->estaEnGlobo()) {
        kirby->desinflarGlobo();
    }
}

Kirby* Nivel::getKirby() const { return kirby; }
const Viento* Nivel::getViento() const { return viento; }
short Nivel::getIdFondo() const { return idFondo; }
bool Nivel::haGanado() const { return victoria; }
bool Nivel::haPerdido() const { return derrota; }

short Nivel::getVidaPuerta() const { return 0; }
short Nivel::getVidaPuertaMax() const { return 0; }
qreal Nivel::getTiempoRestante() const { return 0.0; }
const Campana* Nivel::getCampana() const { return nullptr; }
const CapitanRifles* Nivel::getCapitan() const { return nullptr; }
