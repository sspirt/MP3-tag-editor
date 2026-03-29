#ifndef MEDIAPLAYER_H
#define MEDIAPLAYER_H

#include <QMediaPlayer>
#include <QAudioOutput>

class Player : public QMediaPlayer
{
    Q_OBJECT
public:
    explicit Player(QObject *parent = nullptr);
    void onVolumeChanged(int value);
    bool playPause();
    void fastForward();
    void rewind();

private:
    QAudioOutput *audio;
};

#endif // MEDIAPLAYER_H
