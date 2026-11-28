#include "Mortero.h"
#include "logica/Constantes.h"

Mortero::Mortero(const QPointF& puntoImpacto, qreal tiempoAviso,
                 short danio, qreal radioExplosion)
    : Proyectil(puntoImpacto.x(), -40.0, 0.0, 0.0, Constantes::GRAVEDAD_BASE, danio, 250.0),
      puntoImpacto(puntoImpacto),
      tiempoAviso(1.5),
      tiempoTranscurrido(0.0),
      enAviso(true),
      exploto(false),
      radioExplosion(90.0) {
    if (tiempoAviso > 0.0) {
        this->tiempoAviso = tiempoAviso;
    }
    if (radioExplosion > 0.0) {
        this->radioExplosion = radioExplosion;
    }
    spriteId = Constantes::SPR_MORTERO;
    ancho = 44.0;
    alto = 44.0;

    posX = puntoImpacto.x() - ancho / 2.0;
    posY = -40.0;
    modeloTrayectoria.setOrigen(posX, posY);
}

void Mortero::actualizar(qreal dt) {
    if (!activa || dt < 0.0) {
        return;
    }

    tiempoTranscurrido += dt;

    if (enAviso) {
        if (tiempoTranscurrido >= tiempoAviso) {
            enAviso = false;
            tiempoVuelo = 0.0;
        }
        return;
    }

    tiempoVuelo += dt;
    QPointF nuevaPos = modeloTrayectoria.calcularPosicion(tiempoVuelo);
    posX = nuevaPos.x();
    posY = nuevaPos.y();

    if (posY + alto >= puntoImpacto.y()) {
        posY = puntoImpacto.y() - alto;
        exploto = true;
        activa = false;
    }
}

bool Mortero::estaEnAviso() const {
    return enAviso;
}

bool Mortero::haExplotado() const {
    return exploto;
}

QPointF Mortero::getPuntoImpacto() const {
    return puntoImpacto;
}

qreal Mortero::getProgresoAviso() const {
    if (tiempoAviso <= 0.0) {
        return 1.0;
    }
    qreal progreso = tiempoTranscurrido / tiempoAviso;
    if (progreso > 1.0) {
        return 1.0;
    }
    return progreso;
}

qreal Mortero::getRadioExplosion() const {
    return radioExplosion;
}
