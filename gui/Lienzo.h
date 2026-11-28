#ifndef LIENZO_H
#define LIENZO_H

#include <QPixmap>
#include <QVector>
#include <QWidget>

class Entidad;
class Escalon;
class Juego;
class Mortero;
class Nivel;
class Proyectil;
class QPaintEvent;
class Tronco;

class Lienzo : public QWidget {
    Q_OBJECT

private:
    const Juego* juego;
    QVector<QPixmap> sprites;
    QVector<QPixmap> fondos;
    qreal faseAnimacion;

    void cargarRecursos();
    void dibujarFondo(QPainter& painter, short idFondo);
    void dibujarEscenarioExtra(QPainter& painter);
    void dibujarEntidades(QPainter& painter);
    void dibujarEscalon(QPainter& painter, const Escalon* escalon);
    void dibujarTronco(QPainter& painter, const Tronco* tronco);
    void dibujarMortero(QPainter& painter, const Mortero* mortero);
    void dibujarProyectil(QPainter& painter, const Proyectil* proyectil);
    void dibujarSpriteEntidad(QPainter& painter, const Entidad* entidad,
                              const Nivel* nivel, int cuadroGlobal);
    void dibujarViento(QPainter& painter);
    void dibujarHUD(QPainter& painter);

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit Lienzo(const Juego* juego, QWidget* parent = nullptr);

    void avanzarAnimacion(qreal dt);
};

#endif
