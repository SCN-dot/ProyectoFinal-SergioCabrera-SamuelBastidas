#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include <QSet>

class QComboBox;
class QKeyEvent;
class QPushButton;
class QStackedWidget;
class QTimer;
class Audio;
class Juego;
class Lienzo;

class VentanaPrincipal : public QMainWindow {
    Q_OBJECT

private:
    Juego* juego;
    Audio* audio;
    Lienzo* lienzo;

    QStackedWidget* paginas;
    QComboBox* comboNivel;
    QComboBox* comboDificultad;
    QPushButton* btnIniciar;
    QTimer* timerJuego;

    QSet<int> teclasActivas;

    void construirMenu();
    void procesarEntradaContinua(qreal dt);
    void verificarFinDePartida();

private slots:
    void iniciarPartida();
    void tickJuego();
    void volverAlMenu();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

public:
    explicit VentanaPrincipal(QWidget* parent = nullptr);
    ~VentanaPrincipal() override;
};

#endif
