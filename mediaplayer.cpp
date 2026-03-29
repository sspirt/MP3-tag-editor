#include "mediaplayer.h"

Player::Player(QObject *parent) : QMediaPlayer(parent), audio(new QAudioOutput(this)) {
    setAudioOutput(audio);
    audio->setVolume(1);
}

void Player::onVolumeChanged(int value) {
    audio->setVolume(qBound(0.0, value / 100.0, 1.0));
}

bool Player::playPause() {
    if (this->isPlaying()) {
        this->pause();
        return true;
    }
    this->play();
    return false;
}

void Player::fastForward() {
    qint64 value = this->position() + 5000;
    if (value > this->duration()) {
        value = this->duration();
    }
    this->setPosition(value);
}

void Player::rewind() {
    qint64 value = this->position() - 5000;
    if (value > this->duration()) {
        value = this->duration();
    }
    this->setPosition(value);
}
