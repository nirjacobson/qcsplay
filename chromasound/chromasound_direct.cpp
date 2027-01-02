#include "chromasound_direct.h"
#include "direct/gpio.h"

Chromasound_Direct::Chromasound_Direct()
    : _timeOffset(0)
{
    _gpioFd = gpio_init();

    _vgmPlayer = new VGMPlayer(this);
    _vgmPlayer->setMode(VGMPlayer::Mode::Playback);
    reset();

    connect(_vgmPlayer, &VGMPlayer::pcmUploadStarted, this, &Chromasound::pcmUploadStarted);
    connect(_vgmPlayer, &VGMPlayer::pcmUploadFinished, this, &Chromasound::pcmUploadFinished);
}

Chromasound_Direct::~Chromasound_Direct()
{
    halt();
    reset();

    delete _vgmPlayer;

    gpio_close(_gpioFd);
}

quint32 Chromasound_Direct::position()
{
    uint32_t time = _vgmPlayer->time();
    uint32_t introLength = _vgmPlayer->introLength();
    uint32_t loopLength = _vgmPlayer->loopLength();
    uint32_t length = _vgmPlayer->length();

    if (loopLength <= 0) {
        if (_vgmPlayer->isPlaying() && (time + _timeOffset) >= length) {
            stop();
            emit stopped();
            return 0;
        }
        return (time + _timeOffset);
    }

    if (introLength <= 0) {
        return (_timeOffset + (time % length));
    } else {
        uint32_t t = _timeOffset + time;
        return ((t < introLength)
                ? t
                : (((t - introLength) % loopLength) + introLength));
    }
}

void Chromasound_Direct::play(const QByteArray& vgm, const int currentOffsetSamples, const int currentOffsetData)
{
    halt();
    reset();

    _timeOffset = currentOffsetSamples;

    _vgmPlayer->setVGM(vgm, currentOffsetData);
    _vgmPlayer->start();
}

void Chromasound_Direct::play()
{
    _vgmPlayer->start();
}

void Chromasound_Direct::pause()
{
    _vgmPlayer->pause();
    _vgmPlayer->wait();
}

void Chromasound_Direct::stop()
{
    halt();
    reset();

    _vgmPlayer->setTime(0);
    _timeOffset = 0;
}

bool Chromasound_Direct::isPlaying() const
{
    return _vgmPlayer->isPlaying();
}

bool Chromasound_Direct::isPaused() const
{
    return _vgmPlayer->isPaused();
}

void Chromasound_Direct::halt()
{
    _vgmPlayer->stop();
    _vgmPlayer->quit();
    _vgmPlayer->wait();
}

void Chromasound_Direct::reset()
{
    gpio_write(_gpioFd, 2, 0);
    QThread::usleep(10000);

    gpio_write(_gpioFd, 2, 1);
    QThread::usleep(10000);
}
