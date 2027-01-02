#ifndef CHROMASOUND_DIRECT_H
#define CHROMASOUND_DIRECT_H

#include <QThread>

#include "chromasound.h"
#include "direct/vgmplayer.h"

class Chromasound_Direct : public Chromasound
{
    public:
        Chromasound_Direct();
        ~Chromasound_Direct();

        quint32 position();
        void play(const QByteArray& vgm, const int currentOffsetSamples, const int currentOffsetData);
        void play();
        void pause();
        void stop();
        bool isPlaying() const;
        bool isPaused() const;

    private:
        int _gpioFd;

        VGMPlayer* _vgmPlayer;

        long _timeOffset;

        void halt();
        void reset();
};

#endif // CHROMASOUND_DIRECT_H
