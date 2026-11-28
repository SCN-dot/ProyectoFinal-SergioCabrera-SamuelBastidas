#include "Audio.h"
#include "logica/Constantes.h"
#include <QFile>
#include <QUrl>
#include <stdexcept>

#ifdef TIENE_MULTIMEDIA
#include <QAudioOutput>
#include <QMediaPlayer>
#include <QSoundEffect>
#endif

Audio::Audio(QObject* parent)
    : QObject(parent),
#ifdef TIENE_MULTIMEDIA
      reproductorMusica(nullptr),
      salidaAudio(nullptr),
#endif
      inicializado(false) {

    const QString rutas[Constantes::SND_TOTAL] = {
        ":/recursos/sonidos/impacto.wav",
        ":/recursos/sonidos/campana.wav",
        ":/recursos/sonidos/adoquin.wav",
        ":/recursos/sonidos/comer.wav",
        ":/recursos/sonidos/puerta.wav",
        ":/recursos/sonidos/mortero.wav"
    };

    for (short i = 0; i < Constantes::SND_TOTAL; ++i) {
        if (!QFile::exists(rutas[i])) {
            throw std::runtime_error("No se pudo encontrar el recurso de audio requerido.");
        }
    }
    if (!QFile::exists(":/recursos/sonidos/musica_fondo.wav")) {
        throw std::runtime_error("No se pudo encontrar la música de fondo en recursos.");
    }

#ifdef TIENE_MULTIMEDIA
    reproductorMusica = new QMediaPlayer(this);
    salidaAudio = new QAudioOutput(this);
    salidaAudio->setVolume(0.35);
    reproductorMusica->setAudioOutput(salidaAudio);
    reproductorMusica->setSource(QUrl("qrc:/recursos/sonidos/musica_fondo.wav"));
    reproductorMusica->setLoops(QMediaPlayer::Infinite);

    efectos.resize(Constantes::SND_TOTAL);
    for (short i = 0; i < Constantes::SND_TOTAL; ++i) {
        efectos[i] = nullptr;
        cargarEfecto(i, rutas[i]);
    }
#endif

    inicializado = true;
}

Audio::~Audio() {
    detenerMusicaFondo();
}

void Audio::cargarEfecto(short indice, const QString& rutaRecurso) {
#ifdef TIENE_MULTIMEDIA
    if (indice < 0 || indice >= Constantes::SND_TOTAL) {
        throw std::out_of_range("Índice de efecto sonoro fuera de rango.");
    }
    QSoundEffect* sfx = new QSoundEffect(this);
    sfx->setSource(QUrl("qrc" + rutaRecurso));
    sfx->setVolume(0.65);
    efectos[indice] = sfx;
#else
    Q_UNUSED(indice);
    Q_UNUSED(rutaRecurso);
#endif
}

void Audio::iniciarMusicaFondo() {
#ifdef TIENE_MULTIMEDIA
    if (inicializado && reproductorMusica != nullptr) {
        reproductorMusica->play();
    }
#endif
}

void Audio::detenerMusicaFondo() {
#ifdef TIENE_MULTIMEDIA
    if (reproductorMusica != nullptr) {
        reproductorMusica->stop();
    }
#endif
}

void Audio::reproducirEventos(const QList<short>& eventos) {
#ifdef TIENE_MULTIMEDIA
    if (!inicializado) {
        return;
    }
    for (int i = 0; i < eventos.size(); ++i) {
        short id = eventos[i];
        if (id >= 0 && id < efectos.size() && efectos[id] != nullptr) {
            efectos[id]->play();
        }
    }
#else
    Q_UNUSED(eventos);
#endif
}
