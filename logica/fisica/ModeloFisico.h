#ifndef MODELOFISICO_H
#define MODELOFISICO_H

#include <QPointF>
#include <QtGlobal>

class ModeloFisico {
protected:
    qreal x0;
    qreal y0;

public:
    explicit ModeloFisico(qreal x0 = 0.0, qreal y0 = 0.0);
    virtual ~ModeloFisico() = default;

    virtual QPointF calcularPosicion(qreal t) const = 0;

    void setOrigen(qreal x, qreal y);
    qreal getX0() const;
    qreal getY0() const;
};

#endif
