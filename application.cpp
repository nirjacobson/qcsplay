#include "application.h"
#include "player/player.h"

#include <QFile>

Application::Application(int &argc, char **argv, int flags)
    : QApplication(argc, argv, flags)
    , _paused(false)
    , _ignoreCSTime(false)
    , _output(nullptr)
    , _chromasound(nullptr)
    , _player(nullptr)
{
    setupChromasound();
}

const QString Application::DefaultStyleSheetPath = ":/styles/modern.css";

QString Application::defaultStyleSheet()
{
    QFile file(DefaultStyleSheetPath);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString::fromUtf8(file.readAll());
    }

    return QString();
}

void Application::applyDefaultStyleSheet()
{
    setStyleSheet(defaultStyleSheet());
}

Application::~Application()
{
    if (_output) {
        _output->stop();
        _output->destroy();
    }

    delete _chromasound;
}


void Application::pause()
{
    _chromasound->pause();
    _paused = true;
}

bool Application::paused() const
{
    return _paused;
}

void Application::stop()
{
    _chromasound->stop();
    _paused = false;
}

bool Application::isPlaying() const
{
    return _chromasound->isPlaying();
}

Chromasound& Application::chromasound()
{
    return *_chromasound;
}

void Application::setupChromasound()
{
#ifdef Q_OS_WIN
    QSettings settings(QCSPlay::SettingsFile, QSettings::IniFormat);
#else
    QSettings settings(QCSPlay::Organization, QCSPlay::Application);
#endif

    int audioBufferSize = settings.value(QCSPlay::AudioBufferSizeKey, 1024).toInt();
    int readBufferSize = settings.value(QCSPlay::ReadBufferSizeKey, 1).toInt();

    if (_output) {
        _output->stop();
        _output->destroy();
    }

    if (_chromasound) {
        delete _chromasound;
    }

    QString outputDevice = settings.value(QCSPlay::OutputDeviceKey, QCSPlay::Emulator).toString();

    if (outputDevice == QCSPlay::Emulator) {
        _output = AudioOutput<int16_t>::instance();
        _output->init();

        QString emuOutputDevice = settings.value(QCSPlay::EmulatorOutputDeviceKey, QString::fromStdString(AudioOutput<int16_t>::instance()->devices()[AudioOutput<int16_t>::instance()->defaultDeviceIndex()])).toString();
        _output->open(emuOutputDevice.toStdString(), audioBufferSize);
        _chromasound = new Chromasound_Emu(readBufferSize);
        _output->producer(dynamic_cast<Chromasound_Emu*>(_chromasound));
        _output->start();
    } else if (outputDevice == QCSPlay::ChromasoundDirect) {
#ifdef Q_OS_LINUX
        _chromasound = new Chromasound_Direct();
#endif
    }

    connect(_chromasound, &Chromasound::pcmUploadStarted, this, &Application::pcmUploadStarted);
    connect(_chromasound, &Chromasound::pcmUploadFinished, this, &Application::pcmUploadFinished);
}

void Application::setWindow(Player* player)
{
    _player = player;
}

void Application::showWindow()
{
    _player->show();
}



bool Application::isRaspberryPi()
{
    QFile cpuinfo("/proc/cpuinfo");

    if (cpuinfo.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (cpuinfo.isReadable()) {
            QString contents = cpuinfo.readAll();
            QTextStream textStream(&contents);

            while (!textStream.atEnd()) {
                QString line = textStream.readLine();

                if (line.startsWith("Model")) {
                    cpuinfo.close();
                    return line.contains("Raspberry Pi");
                }
            }
        }

        cpuinfo.close();
    } else {
        qDebug() << cpuinfo.errorString();
    }

    return false;
}

