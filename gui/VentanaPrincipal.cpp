#include "VentanaPrincipal.h"
#include "Audio.h"
#include "Lienzo.h"
#include "logica/Constantes.h"
#include "logica/entidades/Kirby.h"
#include "logica/juego/Juego.h"
#include "logica/juego/Nivel.h"

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMessageBox>
#include <QPaintEvent>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

namespace {

class MenuFondoWidget : public QWidget {
private:
    QPixmap fondoOriginal;
    QPixmap fondoEscalado;
    QSize ultimoTamano;
    qreal ultimoDpr;

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

        if (fondoOriginal.isNull()) {
            painter.fillRect(rect(), QColor(18, 24, 46));
            return;
        }

        const qreal dpr = devicePixelRatioF();
        if (fondoEscalado.isNull() || ultimoTamano != size() || ultimoDpr != dpr) {
            const QSize tamFisico(qRound(width() * dpr), qRound(height() * dpr));
            QPixmap escalado = fondoOriginal.scaled(
                tamFisico, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
            const int x = (escalado.width() - tamFisico.width()) / 2;
            const int y = (escalado.height() - tamFisico.height()) / 2;
            fondoEscalado = escalado.copy(x, y, tamFisico.width(), tamFisico.height());
            fondoEscalado.setDevicePixelRatio(dpr);
            ultimoTamano = size();
            ultimoDpr = dpr;
        }

        painter.drawPixmap(0, 0, fondoEscalado);
    }

public:
    explicit MenuFondoWidget(const QString& rutaFondo, QWidget* parent = nullptr)
        : QWidget(parent),
          fondoOriginal(rutaFondo),
          ultimoDpr(0.0) {
    }
};

}

VentanaPrincipal::VentanaPrincipal(QWidget* parent)
    : QMainWindow(parent),
      juego(new Juego()),
      audio(new Audio(this)),
      lienzo(nullptr),
      paginas(new QStackedWidget(this)),
      comboNivel(nullptr),
      comboDificultad(nullptr),
      btnIniciar(nullptr),
      timerJuego(new QTimer(this)) {
    setWindowTitle("Kirby en la Navidad Negra (1822) - Informática II UdeA");
    resize(1000, 620);

    construirMenu();

    lienzo = new Lienzo(juego, this);
    paginas->addWidget(lienzo);

    setCentralWidget(paginas);
    paginas->setCurrentIndex(0);

    connect(timerJuego, &QTimer::timeout, this, &VentanaPrincipal::tickJuego);
}

VentanaPrincipal::~VentanaPrincipal() {
    timerJuego->stop();
    delete juego;
    juego = nullptr;
}

void VentanaPrincipal::construirMenu() {
    MenuFondoWidget* menu = new MenuFondoWidget(":/recursos/fondos/fondo_menu.png", this);

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(menu);
    layoutPrincipal->setContentsMargins(24, 24, 26, 22);
    layoutPrincipal->setSpacing(0);
    layoutPrincipal->addStretch(1);

    QFrame* tarjeta = new QFrame(menu);
    tarjeta->setObjectName("tarjetaMenu");
    tarjeta->setFixedWidth(332);
    tarjeta->setStyleSheet(
        "QFrame#tarjetaMenu {"
        "  background-color: rgba(10, 15, 30, 0.40);"
        "  border: 1.5px solid rgba(212, 175, 55, 0.75);"
        "  border-radius: 14px;"
        "}"
        "QLabel {"
        "  background: transparent;"
        "  color: #fff2c4;"
        "  font-size: 12px;"
        "  font-weight: bold;"
        "}"
        "QLabel#lblControles {"
        "  color: #dbe4f8;"
        "  font-size: 11px;"
        "  font-weight: normal;"
        "}"
        "QComboBox {"
        "  background-color: rgba(14, 20, 42, 0.45);"
        "  color: #ffffff;"
        "  border: 1px solid rgba(212, 175, 55, 0.55);"
        "  border-radius: 7px;"
        "  padding: 6px 10px;"
        "  font-size: 13px;"
        "}"
        "QComboBox:hover {"
        "  background-color: rgba(22, 32, 64, 0.60);"
        "  border-color: #f0cf65;"
        "}"
        "QComboBox QAbstractItemView {"
        "  background-color: #151d38;"
        "  color: #ffffff;"
        "  selection-background-color: #c74170;"
        "  selection-color: #ffffff;"
        "  border: 1px solid #d4af37;"
        "  outline: none;"
        "}"
        "QPushButton#btnIniciar {"
        "  background-color: rgba(214, 69, 118, 0.85);"
        "  color: #ffffff;"
        "  font-weight: bold;"
        "  font-size: 15px;"
        "  padding: 10px 18px;"
        "  border: 1.5px solid #f2c864;"
        "  border-radius: 8px;"
        "}"
        "QPushButton#btnIniciar:hover {"
        "  background-color: #e85889;"
        "}"
        "QPushButton#btnIniciar:pressed {"
        "  background-color: #b83563;"
        "}"
    );

    QVBoxLayout* layoutTarjeta = new QVBoxLayout(tarjeta);
    layoutTarjeta->setContentsMargins(18, 16, 18, 14);
    layoutTarjeta->setSpacing(7);

    QLabel* lblNivel = new QLabel("Nivel", tarjeta);
    comboNivel = new QComboBox(tarjeta);
    comboNivel->addItem("Nivel 1: Iglesia de Santiago", 1);
    comboNivel->addItem("Nivel 2: Plaza de Nariño", 2);

    QLabel* lblDif = new QLabel("Dificultad", tarjeta);
    comboDificultad = new QComboBox(tarjeta);
    comboDificultad->addItem("Fácil", Constantes::DIFICULTAD_FACIL);
    comboDificultad->addItem("Normal", Constantes::DIFICULTAD_NORMAL);
    comboDificultad->addItem("Difícil", Constantes::DIFICULTAD_DIFICIL);
    comboDificultad->setCurrentIndex(1);

    btnIniciar = new QPushButton("Iniciar Partida", tarjeta);
    btnIniciar->setObjectName("btnIniciar");
    btnIniciar->setCursor(Qt::PointingHandCursor);
    connect(btnIniciar, &QPushButton::clicked, this, &VentanaPrincipal::iniciarPartida);

    QLabel* lblControles = new QLabel(
        "Flechas/WASD: Mover · Espacio: Saltar\n"
        "X: Globo · C: Cancelar globo · Esc: Menú",
        tarjeta);
    lblControles->setObjectName("lblControles");
    lblControles->setAlignment(Qt::AlignCenter);

    layoutTarjeta->addWidget(lblNivel);
    layoutTarjeta->addWidget(comboNivel);
    layoutTarjeta->addSpacing(2);
    layoutTarjeta->addWidget(lblDif);
    layoutTarjeta->addWidget(comboDificultad);
    layoutTarjeta->addSpacing(8);
    layoutTarjeta->addWidget(btnIniciar);
    layoutTarjeta->addSpacing(4);
    layoutTarjeta->addWidget(lblControles);

    QHBoxLayout* filaInferior = new QHBoxLayout();
    filaInferior->addStretch(1);
    filaInferior->addWidget(tarjeta);
    layoutPrincipal->addLayout(filaInferior);

    paginas->addWidget(menu);
}

void VentanaPrincipal::iniciarPartida() {
    short nivelElegido = static_cast<short>(comboNivel->currentData().toInt());
    short difElegida = static_cast<short>(comboDificultad->currentData().toInt());

    teclasActivas.clear();
    juego->setDificultad(difElegida);
    juego->cambiarNivel(nivelElegido);

    paginas->setCurrentIndex(1);
    lienzo->setFocus();
    audio->iniciarMusicaFondo();
    timerJuego->start(16);
}

void VentanaPrincipal::volverAlMenu() {
    timerJuego->stop();
    audio->detenerMusicaFondo();
    teclasActivas.clear();
    paginas->setCurrentIndex(0);
}

void VentanaPrincipal::procesarEntradaContinua(qreal dt) {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr || nivel->getKirby() == nullptr) {
        return;
    }

    Kirby* kirby = nivel->getKirby();
    qreal dx = 0.0;
    qreal dy = 0.0;

    if (teclasActivas.contains(Qt::Key_Left) || teclasActivas.contains(Qt::Key_A)) {
        dx -= 1.0;
    }
    if (teclasActivas.contains(Qt::Key_Right) || teclasActivas.contains(Qt::Key_D)) {
        dx += 1.0;
    }
    if (teclasActivas.contains(Qt::Key_Up) || teclasActivas.contains(Qt::Key_W)) {
        dy -= 1.0;
    }
    if (teclasActivas.contains(Qt::Key_Down) || teclasActivas.contains(Qt::Key_S)) {
        dy += 1.0;
    }

    if (juego->getNumeroNivelActual() == 2) {
        if (dx != 0.0 || dy != 0.0) {
            kirby->moverCenital(dx, dy, dt);
        }
    } else {
        if (dx != 0.0) {
            kirby->moverHorizontal(dx, dt);
        }
    }
}

void VentanaPrincipal::tickJuego() {
    qreal dt = 0.016;
    procesarEntradaContinua(dt);
    juego->actualizar(dt);

    Nivel* nivel = juego->obtenerNivel();
    if (nivel != nullptr) {
        audio->reproducirEventos(nivel->tomarEventos());
    }

    lienzo->avanzarAnimacion(dt);
    lienzo->update();
    verificarFinDePartida();
}

void VentanaPrincipal::verificarFinDePartida() {
    Nivel* nivel = juego->obtenerNivel();
    if (nivel == nullptr) {
        return;
    }

    if (nivel->haGanado()) {
        timerJuego->stop();
        audio->detenerMusicaFondo();

        if (juego->getNumeroNivelActual() == 1) {
            QMessageBox::StandardButton resp = QMessageBox::question(
                this,
                "¡Victoria en la Iglesia de Santiago!",
                "Kirby construyó la escalera, soltó la campana y selló la puerta de la Iglesia de Santiago.\n"
                "¿Deseas avanzar al Nivel 2 (Plaza de Nariño)?",
                QMessageBox::Yes | QMessageBox::No);
            if (resp == QMessageBox::Yes) {
                teclasActivas.clear();
                juego->cambiarNivel(2);
                audio->iniciarMusicaFondo();
                timerJuego->start(16);
                return;
            }
        } else {
            QMessageBox::information(
                this,
                "¡Victoria Histórica!",
                "¡Sobreviviste los 120 segundos en la Plaza de Nariño frente al Capitán de Rifles!");
        }
        volverAlMenu();
    } else if (nivel->haPerdido()) {
        timerJuego->stop();
        audio->detenerMusicaFondo();
        QMessageBox::warning(
            this,
            "Derrota",
            "Las fuerzas republicanas lograron superar la defensa.\n¡Inténtalo de nuevo!");
        volverAlMenu();
    }
}

void VentanaPrincipal::keyPressEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) {
        return;
    }

    int tecla = event->key();
    teclasActivas.insert(tecla);

    if (paginas->currentIndex() != 1 || juego->obtenerNivel() == nullptr) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    Kirby* kirby = juego->obtenerNivel()->getKirby();
    if (kirby == nullptr) {
        return;
    }

    if (tecla == Qt::Key_Space) {
        kirby->saltar();
    } else if (tecla == Qt::Key_X) {
        kirby->inflarGlobo();
    } else if (tecla == Qt::Key_C) {
        juego->obtenerNivel()->activarAccionKirby();
    } else if (tecla == Qt::Key_Escape) {
        volverAlMenu();
    }
}

void VentanaPrincipal::keyReleaseEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) {
        return;
    }
    teclasActivas.remove(event->key());
}
