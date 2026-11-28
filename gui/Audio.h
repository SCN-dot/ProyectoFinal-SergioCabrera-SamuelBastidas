#ifndef AUDIO_H
#define AUDIO_H

#include <QList>
#include <QObject>
#include <QVector>

#ifdef TIENE_MULTIMEDIA
class QAudioOutput;
class QMediaPlayer;
class QSoundEffect;
#endif

class Audio : public QObject {
    Q_OBJECT

private:
#ifdef TIENE_MULTIMEDIA
    QMediaPlayer* reproductorMusica;
    QAudioOutput* salidaAudio;
    QVector<QSoundEffect*> efectos;
#endif
    bool inicializado;

    void cargarEfecto(short indice, const QString& rutaRecurso);

public:
    explicit Audio(QObject* parent = nullptr);
    ~Audio() override;

    void iniciarMusicaFondo();
    void detenerMusicaFondo();
    void reproducirEventos(const QList<short>& eventos);
};

#endif
