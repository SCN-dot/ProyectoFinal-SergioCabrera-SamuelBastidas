#ifndef MOVPARABOLICO_H
#define MOVPARABOLICO_H

#include "ModeloFisico.h"

class MovParabolico : public ModeloFisico {
private:
    qreal v0;
    qreal theta;
    qreal g;

public:
    MovParabolico(qreal x0 = 0.0, qreal y0 = 0.0,
                  qreal v0 = 0.0, qreal theta = 0.0, qreal g = 980.0);

    QPointF calcularPosicion(qreal t) const override;

    void setParametros(qreal v0, qreal theta, qreal g);
    void setV0(qreal v0);
    void setTheta(qreal theta);
    void setGravedad(qreal g);

    qreal getV0() const;
    qreal getTheta() const;
    qreal getGravedad() const;
};

#endif
