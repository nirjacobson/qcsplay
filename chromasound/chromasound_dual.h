#ifndef CHROMASOUND_DUAL_H
#define CHROMASOUND_DUAL_H

#include "chromasound.h"

class Chromasound_Dual : public Chromasound
{
    public:
    Chromasound_Dual(Chromasound* chromasound1, Chromasound* chromasound2);
        ~Chromasound_Dual();

        // Chromasound interface
    public:
        quint32 position();
        void setPosition(const float pos);
        virtual void play(const QByteArray& vgm, const int currentOffsetSamples, const int currentOffsetData);
        void play();
        void pause();
        void stop();
        bool isPlaying() const;
        bool isPaused() const;

        Chromasound* chromasound1();
        Chromasound* chromasound2();

    private:
        Chromasound* _chromasound1;
        Chromasound* _chromasound2;
};

#endif // CHROMASOUND_DUAL_H
