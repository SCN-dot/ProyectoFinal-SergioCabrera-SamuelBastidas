#include "Lienzo.h"
#include "logica/Constantes.h"
#include "logica/entidades/BolaCadena.h"
#include "logica/entidades/Campana.h"
#include "logica/entidades/CapitanRifles.h"
#include "logica/entidades/Enemigo.h"
#include "logica/entidades/Entidad.h"
#include "logica/entidades/Escalon.h"
#include "logica/entidades/Kirby.h"
#include "logica/entidades/Mortero.h"
#include "logica/entidades/Proyectil.h"
#include "logica/entidades/Tronco.h"
#include "logica/fisica/Viento.h"
#include "logica/juego/Juego.h"
#include "logica/juego/Nivel.h"
#include "logica/juego/Nivel1.h"

#include <QFont>
#include <QPaintEvent>
#include <QPainter>
#include <QPen>
#include <QtMath>
#include <cmath>
#include <stdexcept>

Lienzo::Lienzo(const Juego* juego, QWidget* parent)
    : QWidget(parent),
      juego(juego),
      faseAnimacion(0.0) {
    setMinimumSize(1000, 600);
    setFocusPolicy(Qt::StrongFocus);
    cargarRecursos();
}

void Lienzo::cargarRecursos() {
    const QString rutasSprites[Constantes::SPR_TOTAL] = {
        ":/recursos/sprites/kirby_reposo.png",
        ":/recursos/sprites/kirby_caminando.png",
        ":/recursos/sprites/kirby_saltando.png",
        ":/recursos/sprites/kirby_globo.png",
        ":/recursos/sprites/kirby_roca.png",
        ":/recursos/sprites/soldado.png",
        ":/recursos/sprites/oficial_patriota.png",
        ":/recursos/sprites/capitan_rifles.png",
        ":/recursos/sprites/proyectil.png",
        ":/recursos/sprites/mortero.png",
        ":/recursos/sprites/campana.png",
        ":/recursos/sprites/bola_cadena.png",
        ":/recursos/sprites/barricada.png",
        ":/recursos/sprites/adoquin.png",
        ":/recursos/sprites/alimento.png"
    };

    sprites.resize(Constantes::SPR_TOTAL);
    for (int i = 0; i < Constantes::SPR_TOTAL; ++i) {
        QPixmap px(rutasSprites[i]);
        if (px.isNull()) {
            throw std::runtime_error("Error al cargar un sprite desde recursos.");
        }
        sprites[i] = px;
    }

    const QString rutasFondos[2] = {
        ":/recursos/fondos/fondo_nivel1.png",
        ":/recursos/fondos/fondo_nivel2.png"
    };

    fondos.resize(2);
    for (int i = 0; i < 2; ++i) {
        QPixmap bg(rutasFondos[i]);
        if (bg.isNull()) {
            throw std::runtime_error("Error al cargar un fondo de nivel desde recursos.");
        }
        fondos[i] = bg;
    }
}

void Lienzo::avanzarAnimacion(qreal dt) {
    faseAnimacion += dt;
}

void Lienzo::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    if (juego == nullptr || juego->obtenerNivel() == nullptr) {
        painter.fillRect(rect(), Qt::black);
        return;
    }

    qreal escalaX = static_cast<qreal>(width()) / Constantes::ANCHO_ESCENARIO;
    qreal escalaY = static_cast<qreal>(height()) / Constantes::ALTO_ESCENARIO;
    painter.scale(escalaX, escalaY);

    Nivel* nivel = juego->obtenerNivel();
    dibujarFondo(painter, nivel->getIdFondo());
    dibujarEscenarioExtra(painter);
    dibujarEntidades(painter);
    dibujarViento(painter);
    dibujarHUD(painter);
}

void Lienzo::dibujarFondo(QPainter& painter, short idFondo) {
    if (idFondo >= 0 && idFondo < fondos.size()) {
        painter.drawPixmap(0, 0,
                           static_cast<int>(Constantes::ANCHO_ESCENARIO),
                           static_cast<int>(Constantes::ALTO_ESCENARIO),
                           fondos[idFondo]);
    }
}

void Lienzo::dibujarEscenarioExtra(QPainter& painter) {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr) {
        return;
    }

    const Nivel1* nivel1 = dynamic_cast<const Nivel1*>(nivel);
    if (nivel1 != nullptr) {
        painter.save();
        QPen guiaPen(QColor(232, 208, 162, 120), 1.5, Qt::DashLine);
        painter.setPen(guiaPen);
        painter.setBrush(QColor(175, 120, 62, 26));
        for (short i = nivel1->getEscalonesConstruidos(); i < nivel1->getTotalEscalones(); ++i) {
            QRectF rectPaso = nivel1->getRectanguloEscalon(i);
            if (rectPaso.isValid()) {
                qreal anchoLarguero = 10.0;
                QRectF largueroIzq(rectPaso.left() + 4.0, rectPaso.top(),
                                   anchoLarguero, rectPaso.height());
                QRectF largueroDer(rectPaso.right() - 4.0 - anchoLarguero, rectPaso.top(),
                                   anchoLarguero, rectPaso.height());
                painter.drawRoundedRect(largueroIzq, 2.0, 2.0);
                painter.drawRoundedRect(largueroDer, 2.0, 2.0);

                for (short t = 0; t < 3; ++t) {
                    qreal ty = rectPaso.top() + 4.0 + t * ((rectPaso.height() - 16.0) / 2.0);
                    QRectF travesano(rectPaso.left() + 6.0, ty,
                                     rectPaso.width() - 12.0, 8.0);
                    painter.drawRoundedRect(travesano, 2.0, 2.0);
                }
            }
        }
        painter.restore();
    }

    const Campana* campana = nivel->getCampana();
    if (campana != nullptr) {
        painter.save();
        qreal anclaX = 155.0 + campana->getAncho() / 2.0;
        if (!campana->estaSuelta()) {
            QPen cuerdaPen(QColor(168, 126, 72), 3.0, Qt::SolidLine, Qt::RoundCap);
            painter.setPen(cuerdaPen);
            qreal cx = campana->getPosX() + campana->getAncho() / 2.0;
            painter.drawLine(QPointF(anclaX, 60.0),
                             QPointF(cx, campana->getPosY() + 12.0));
        } else if (!campana->estaCubriendoPuerta()) {

            painter.setPen(QPen(QColor(168, 126, 72), 3.0, Qt::SolidLine, Qt::RoundCap));
            painter.drawLine(QPointF(anclaX, 60.0), QPointF(anclaX, 88.0));

            qreal cx = campana->getPosX() + campana->getAncho() / 2.0;
            painter.setPen(QPen(QColor(255, 225, 120, 175), 2.0, Qt::DashLine));
            painter.drawLine(QPointF(cx - 14.0, qMax(60.0, campana->getPosY() - 55.0)),
                             QPointF(cx - 14.0, campana->getPosY()));
            painter.drawLine(QPointF(cx + 14.0, qMax(60.0, campana->getPosY() - 55.0)),
                             QPointF(cx + 14.0, campana->getPosY()));
        } else {

            QRectF caja = campana->cajaColision().adjusted(-8.0, -6.0, 8.0, 4.0);
            painter.setBrush(QColor(255, 215, 90, 75));
            painter.setPen(QPen(QColor(255, 235, 130, 210), 2.2));
            painter.drawRoundedRect(caja, 10.0, 10.0);
        }
        painter.restore();
    }

    const CapitanRifles* capitan = nivel->getCapitan();
    if (capitan != nullptr && capitan->estaActiva()) {
        const BolaCadena* bola = capitan->getBolaCadena();
        QPen cadenaPen(QColor(45, 45, 55), 4, Qt::DashLine);
        painter.setPen(cadenaPen);
        painter.drawLine(QPointF(bola->getCentroX(), bola->getCentroY()),
                         QPointF(bola->getPosX() + bola->getAncho() / 2.0,
                                 bola->getPosY() + bola->getAlto() / 2.0));
    }
}

void Lienzo::dibujarEntidades(QPainter& painter) {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr) {
        return;
    }

    QList<const Entidad*> entidades = nivel->entidadesVisibles();
    int cuadroGlobal = static_cast<int>(faseAnimacion * 8.0) % 4;

    for (int i = 0; i < entidades.size(); ++i) {
        const Entidad* e = entidades[i];
        if (e == nullptr || !e->estaActiva()) {
            continue;
        }

        const Escalon* escalon = dynamic_cast<const Escalon*>(e);
        if (escalon != nullptr) {
            dibujarEscalon(painter, escalon);
            continue;
        }

        const Tronco* tronco = dynamic_cast<const Tronco*>(e);
        if (tronco != nullptr) {
            dibujarTronco(painter, tronco);
            continue;
        }

        const Mortero* mortero = dynamic_cast<const Mortero*>(e);
        if (mortero != nullptr) {
            dibujarMortero(painter, mortero);
            if (mortero->estaEnAviso()) {
                continue;
            }
        }

        const Proyectil* proyectil = dynamic_cast<const Proyectil*>(e);
        if (proyectil != nullptr && mortero == nullptr) {
            if (proyectil->esRapidoLigero() || proyectil->esPesadoRoca()) {
                dibujarProyectil(painter, proyectil);
                continue;
            }
        }

        dibujarSpriteEntidad(painter, e, nivel, cuadroGlobal);
    }
}

void Lienzo::dibujarEscalon(QPainter& painter, const Escalon* escalon) {
    QRectF r = escalon->cajaColision();
    painter.save();

    const qreal anchoLarguero = 10.0;
    const QRectF largueroIzq(r.left() + 4.0, r.top(), anchoLarguero, r.height());
    const QRectF largueroDer(r.right() - 4.0 - anchoLarguero, r.top(), anchoLarguero, r.height());

    QPen bordeMadera(QColor(68, 38, 16), 1.8);
    painter.setPen(bordeMadera);
    painter.setBrush(QColor(134, 82, 42));
    painter.drawRoundedRect(largueroIzq, 2.0, 2.0);
    painter.drawRoundedRect(largueroDer, 2.0, 2.0);

    painter.setPen(QPen(QColor(172, 114, 62), 1.3));
    painter.drawLine(QPointF(largueroIzq.left() + 3.0, largueroIzq.top() + 2.0),
                     QPointF(largueroIzq.left() + 3.0, largueroIzq.bottom() - 2.0));
    painter.drawLine(QPointF(largueroDer.left() + 3.0, largueroDer.top() + 2.0),
                     QPointF(largueroDer.left() + 3.0, largueroDer.bottom() - 2.0));

    short nTravesanos = qMax<short>(2, escalon->getCantidadTravesanos());
    qreal altoTravesano = 9.0;
    qreal margenVertical = 3.0;
    qreal espacioUtil = qMax(1.0, r.height() - 2.0 * margenVertical - altoTravesano);

    for (short t = 0; t < nTravesanos; ++t) {
        qreal fraccion = 0.0;
        if (nTravesanos > 1) {
            fraccion = static_cast<qreal>(t) / static_cast<qreal>(nTravesanos - 1);
        }
        qreal ty = r.top() + margenVertical + fraccion * espacioUtil;
        QRectF travesano(r.left() + 5.0, ty, r.width() - 10.0, altoTravesano);

        painter.setPen(bordeMadera);
        painter.setBrush(QColor(178, 118, 64));
        painter.drawRoundedRect(travesano, 2.5, 2.5);

        painter.setPen(Qt::NoPen);
        if (t == 0) {
            painter.setBrush(QColor(228, 178, 112));
        } else {
            painter.setBrush(QColor(206, 148, 88));
        }
        painter.drawRect(QRectF(travesano.left() + 2.0, travesano.top() + 1.5,
                                travesano.width() - 4.0, 2.5));

        painter.setBrush(QColor(56, 32, 14));
        qreal centroY = travesano.center().y();
        painter.drawEllipse(QPointF(largueroIzq.center().x(), centroY), 1.7, 1.7);
        painter.drawEllipse(QPointF(largueroDer.center().x(), centroY), 1.7, 1.7);
    }

    painter.restore();
}

void Lienzo::dibujarTronco(QPainter& painter, const Tronco* tronco) {
    QRectF r = tronco->cajaColision();
    painter.save();

    painter.setPen(QPen(QColor(245, 200, 125, 165), 2.0));
    painter.drawLine(QPointF(r.right() + 4.0, r.y() + 18.0),
                     QPointF(r.right() + 20.0, r.y() + 18.0));
    painter.drawLine(QPointF(r.right() + 6.0, r.y() + r.height() * 0.5),
                     QPointF(r.right() + 26.0, r.y() + r.height() * 0.5));
    painter.drawLine(QPointF(r.right() + 4.0, r.bottom() - 18.0),
                     QPointF(r.right() + 18.0, r.bottom() - 18.0));

    qreal radio = r.height() / 4.0;
    qreal angRad = qDegreesToRadians(tronco->getAnguloRotacion());
    for (int k = 0; k < 2; ++k) {
        QRectF rectLog(r.x(), r.y() + k * (r.height() / 2.0), r.width(), r.height() / 2.0);
        painter.setBrush(QColor(118, 72, 38));
        painter.setPen(QPen(QColor(60, 34, 16), 2.0));
        painter.drawRoundedRect(rectLog, 10.0, 10.0);

        painter.setPen(QPen(QColor(156, 102, 58), 1.6));
        painter.drawLine(QPointF(rectLog.x() + 8.0, rectLog.center().y() - 7.0),
                         QPointF(rectLog.right() - 8.0, rectLog.center().y() - 7.0));
        painter.drawLine(QPointF(rectLog.x() + 6.0, rectLog.center().y() + 7.0),
                         QPointF(rectLog.right() - 10.0, rectLog.center().y() + 7.0));

        QPointF centro(rectLog.x() + radio, rectLog.center().y());
        painter.setBrush(QColor(186, 138, 88));
        painter.setPen(QPen(QColor(78, 46, 22), 1.8));
        painter.drawEllipse(centro, radio * 0.68, radio * 0.68);
        painter.drawEllipse(centro, radio * 0.34, radio * 0.34);

        painter.setPen(QPen(QColor(78, 46, 22), 1.5));
        painter.drawLine(centro, QPointF(centro.x() + qCos(angRad) * (radio * 0.62),
                                         centro.y() + qSin(angRad) * (radio * 0.62)));
    }

    painter.setBrush(QColor(58, 64, 76));
    painter.setPen(QPen(QColor(25, 28, 36), 1.2));
    painter.drawRect(QRectF(r.x() + r.width() * 0.56, r.y() + 1.0, 6.0, r.height() - 2.0));
    painter.drawRect(QRectF(r.x() + r.width() * 0.78, r.y() + 1.0, 6.0, r.height() - 2.0));
    painter.restore();
}

void Lienzo::dibujarMortero(QPainter& painter, const Mortero* mortero) {
    QPointF centro = mortero->getPuntoImpacto();
    qreal radioMax = mortero->getRadioExplosion();
    qreal radioInicial = radioMax * 0.3;
    qreal radio = radioInicial + (radioMax - radioInicial) * mortero->getProgresoAviso();

    int alpha = 140;
    if (mortero->estaEnAviso()) {
        alpha = 95;
    }

    painter.save();
    painter.setBrush(QColor(220, 45, 35, alpha));
    painter.setPen(QPen(QColor(255, 200, 60), 2));
    painter.drawEllipse(centro, radio, radio);
    painter.restore();
}

void Lienzo::dibujarProyectil(QPainter& painter, const Proyectil* proyectil) {
    QRectF r = proyectil->cajaColision();
    QPointF centro = r.center();

    if (proyectil->esRapidoLigero()) {
        qreal vx = proyectil->getVelX();
        qreal vy = proyectil->getVelY();
        qreal norma = qHypot(vx, vy);
        if (norma < 1.0) {
            norma = 1.0;
        }
        qreal dirX = vx / norma;
        qreal dirY = vy / norma;

        painter.save();
        painter.setPen(QPen(QColor(80, 225, 255, 190), 4.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(centro, QPointF(centro.x() - dirX * 22.0, centro.y() - dirY * 22.0));

        painter.setBrush(QColor(95, 235, 255, 140));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(centro, 9.0, 9.0);

        painter.setBrush(QColor(240, 252, 255));
        painter.setPen(QPen(QColor(0, 165, 220), 1.8));
        painter.drawEllipse(r);
        painter.restore();
        return;
    }

    if (proyectil->esPesadoRoca()) {
        qreal pulso = 2.0 * qSin(faseAnimacion * 14.0);

        painter.save();
        painter.setBrush(QColor(255, 75, 25, 115));
        painter.setPen(QPen(QColor(255, 185, 60, 200), 1.8));
        painter.drawEllipse(centro, r.width() * 0.65 + pulso, r.height() * 0.65 + pulso);

        painter.setBrush(QColor(62, 24, 24));
        painter.setPen(QPen(QColor(255, 120, 40), 2.2));
        painter.drawEllipse(r);

        painter.setBrush(QColor(255, 195, 70));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(centro, 4.5, 4.5);
        painter.restore();
    }
}

void Lienzo::dibujarSpriteEntidad(QPainter& painter, const Entidad* e,
                                  const Nivel* nivel, int cuadroGlobal) {
    short sprId = e->getSpriteId();
    if (sprId < 0 || sprId >= sprites.size()) {
        return;
    }

    const QPixmap& sheet = sprites[sprId];
    const bool esHoja4Cuadros = (sheet.width() >= sheet.height() * 2);
    int anchoFrame = sheet.width();
    int idxFrame = 0;
    if (esHoja4Cuadros) {
        anchoFrame = sheet.width() / 4;
        idxFrame = (e->getFrame() + cuadroGlobal) % 4;
    }
    int altoFrame = sheet.height();
    QRect fuente(idxFrame * anchoFrame, 0, anchoFrame, altoFrame);

    QRectF destino = e->cajaColision();
    if (sprId == Constantes::SPR_ALIMENTO && altoFrame > 0) {
        const qreal altoDibujo = 34.0;
        const qreal anchoDibujo = altoDibujo * (static_cast<qreal>(anchoFrame) / altoFrame);
        destino = QRectF(destino.center().x() - anchoDibujo / 2.0,
                         destino.bottom() - altoDibujo,
                         anchoDibujo,
                         altoDibujo);
    } else if (sprId == Constantes::SPR_ADOQUIN) {
        destino.translate(0.0, 2.5);
    } else if (sprId == Constantes::SPR_KIRBY_REPOSO || sprId == Constantes::SPR_KIRBY_ROCA) {
        destino.translate(0.0, 1.0);
    } else if (sprId == Constantes::SPR_CAMPANA) {
        const Campana* camp = dynamic_cast<const Campana*>(e);
        if (camp != nullptr && camp->estaCubriendoPuerta()) {
            destino.translate(0.0, 3.0);
        }
    }

    painter.save();
    const Enemigo* enemigo = dynamic_cast<const Enemigo*>(e);
    if (enemigo != nullptr && enemigo->estaAturdido()) {
        painter.setOpacity(0.6);
    }

    const Kirby* kirby = dynamic_cast<const Kirby*>(e);
    if (kirby != nullptr && kirby->esInvulnerable()) {
        if (static_cast<int>(faseAnimacion * 16.0) % 2 == 0) {
            painter.setOpacity(0.5);
        }
    }

    const bool esNivel2 = (dynamic_cast<const Nivel1*>(nivel) == nullptr);
    if (sprId == Constantes::SPR_ALIMENTO ||
        (kirby != nullptr && (esNivel2 || kirby->getEstado() == ESTADO_SUELO || kirby->getEstado() == ESTADO_ROCA))) {
        painter.save();
        painter.setBrush(QColor(15, 10, 8, 95));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QPointF(destino.center().x(), destino.bottom() - 1.5),
                            destino.width() * 0.38,
                            4.5);
        painter.restore();
    }

    painter.drawPixmap(destino, sheet, fuente);
    painter.restore();
}

void Lienzo::dibujarViento(QPainter& painter) {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr || nivel->getViento() == nullptr) {
        return;
    }

    const Viento* viento = nivel->getViento();
    if (!viento->hayAviso() && !viento->estaActivo()) {
        return;
    }

    painter.save();
    qreal dir = viento->getDireccion();

    if (viento->hayAviso()) {
        painter.setBrush(QColor(20, 40, 80, 180));
        painter.setPen(QPen(QColor(150, 220, 255), 2));
        painter.drawRoundedRect(QRectF(310.0, 64.0, 380.0, 34.0), 8.0, 8.0);
        painter.setPen(QColor(220, 245, 255));
        painter.setFont(QFont("Sans", 11, QFont::Bold));
        QString flecha = "<<<";
        if (dir > 0) {
            flecha = ">>>";
        }
        painter.drawText(QRectF(310.0, 64.0, 380.0, 34.0), Qt::AlignCenter,
                         QString("¡AVISO DE VIENTO %1!").arg(flecha));
    }

    int cantidad = 6;
    QColor colorHoja(170, 220, 160, 160);
    qreal velocidad = 180.0;
    if (viento->estaActivo()) {
        cantidad = 14;
        colorHoja = QColor(120, 210, 110, 220);
        velocidad = 420.0;
    }

    qreal signoDir = -1.0;
    if (dir > 0) {
        signoDir = 1.0;
    }

    painter.setBrush(colorHoja);
    painter.setPen(Qt::NoPen);

    for (int i = 0; i < cantidad; ++i) {
        qreal baseX = std::fmod((i * 97.0) + faseAnimacion * velocidad * signoDir, 1000.0);
        if (baseX < 0.0) {
            baseX += 1000.0;
        }
        qreal baseY = 105.0 + ((i * 53) % 370) + 12.0 * qSin(faseAnimacion * 5.0 + i);
        painter.drawEllipse(QPointF(baseX, baseY), 6.0, 3.0);
    }
    painter.restore();
}

void Lienzo::dibujarHUD(QPainter& painter) {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr) {
        return;
    }

    painter.save();
    painter.setFont(QFont("Sans", 10, QFont::Bold));

    const Kirby* kirby = nivel->getKirby();
    if (kirby != nullptr) {
        painter.setBrush(QColor(15, 20, 35, 190));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawRoundedRect(16, 14, 240, 44, 6, 6);

        qreal ratio = static_cast<qreal>(kirby->getSalud()) / kirby->getSaludMaxima();
        painter.setBrush(QColor(235, 95, 145));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(24, 34, static_cast<int>(224 * ratio), 14, 4, 4);

        QString estadoTxt = "SUELO";
        if (kirby->getEstado() == ESTADO_SALTANDO) {
            estadoTxt = "SALTANDO";
        } else if (kirby->getEstado() == ESTADO_GLOBO) {
            estadoTxt = "GLOBO";
        } else if (kirby->getEstado() == ESTADO_ROCA) {
            estadoTxt = "ROCA";
        }

        painter.setPen(Qt::white);
        painter.drawText(24, 28, QString("Kirby: %1/%2  [%3]")
                                     .arg(kirby->getSalud())
                                     .arg(kirby->getSaludMaxima())
                                     .arg(estadoTxt));
    }

    const Nivel1* nivel1 = dynamic_cast<const Nivel1*>(nivel);
    if (nivel1 != nullptr) {
        const Campana* campana = nivel1->getCampana();
        short construidos = nivel1->getEscalonesConstruidos();
        short total = nivel1->getTotalEscalones();

        QColor colorBorde = Qt::white;
        QColor colorTexto = Qt::white;
        if (nivel1->estaEscaleraCompleta()) {
            colorBorde = QColor(255, 220, 95);
            colorTexto = QColor(255, 232, 130);
        }

        painter.setBrush(QColor(15, 20, 35, 195));
        painter.setPen(QPen(colorBorde, 1.5));
        painter.drawRoundedRect(268, 14, 450, 44, 6, 6);

        qreal anchoBloque = (434.0 - (total - 1) * 6.0) / total;
        for (short b = 0; b < total; ++b) {
            qreal bx = 276.0 + b * (anchoBloque + 6.0);
            if (b < construidos) {
                painter.setBrush(QColor(186, 122, 62));
                painter.setPen(QPen(QColor(92, 52, 22), 1.2));
            } else {
                painter.setBrush(QColor(55, 62, 82));
                painter.setPen(Qt::NoPen);
            }
            painter.drawRoundedRect(QRectF(bx, 35.0, anchoBloque, 13.0), 3.0, 3.0);
        }

        QString textoEscalera;
        if (campana != nullptr && campana->estaCubriendoPuerta()) {
            textoEscalera = "¡Campana asentada! Puerta de la Catedral sellada";
        } else if (campana != nullptr && campana->estaSuelta()) {
            textoEscalera = "¡Campana liberada! Cayendo sobre la puerta...";
        } else {
            textoEscalera = QString("Escalera de mano: %1/%2 bloques — ¡Sube y suelta la campana!")
                                .arg(construidos)
                                .arg(total);
        }

        painter.setFont(QFont("Sans", 9, QFont::Bold));
        painter.setPen(colorTexto);
        painter.drawText(QRectF(274.0, 16.0, 438.0, 18.0), Qt::AlignCenter, textoEscalera);

        painter.setFont(QFont("Sans", 10, QFont::Bold));
        painter.setBrush(QColor(15, 20, 35, 190));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawRoundedRect(730, 14, 254, 44, 6, 6);

        qreal ratioPuerta = static_cast<qreal>(nivel1->getVidaPuerta()) / nivel1->getVidaPuertaMax();
        painter.setBrush(QColor(210, 140, 55));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(738, 34, static_cast<int>(238 * ratioPuerta), 14, 4, 4);

        painter.setPen(Qt::white);
        painter.drawText(738, 28, QString("Puerta Catedral: %1/%2")
                                      .arg(nivel1->getVidaPuerta())
                                      .arg(nivel1->getVidaPuertaMax()));
    } else {
        painter.setBrush(QColor(15, 20, 35, 190));
        painter.setPen(QPen(Qt::white, 1.5));
        painter.drawRoundedRect(760, 14, 224, 44, 6, 6);

        painter.setPen(QColor(255, 225, 110));
        painter.setFont(QFont("Sans", 13, QFont::Bold));
        painter.drawText(QRectF(760, 14, 224, 44), Qt::AlignCenter,
                         QString("Tiempo: %1 s").arg(nivel->getTiempoRestante(), 0, 'f', 1));
    }

    painter.setBrush(QColor(10, 12, 22, 175));
    painter.setPen(Qt::NoPen);
    painter.drawRect(0, 574, 1000, 26);
    painter.setPen(QColor(225, 225, 235));
    painter.setFont(QFont("Sans", 9));
    painter.drawText(QRectF(0, 574, 1000, 26), Qt::AlignCenter,
                     "Flechas / WASD: Mover   |   Espacio: Saltar   |   X: Globo (evadir troncos)   |   C: Cancelar globo   |   Esc: Menú");

    painter.restore();
}
