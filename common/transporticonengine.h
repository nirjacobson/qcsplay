#ifndef TRANSPORTICONENGINE_H
#define TRANSPORTICONENGINE_H

#include <QIconEngine>
#include <QPainter>
#include <QPointer>
#include <QWidget>

// Vector transport-control icons (play, pause, stop, ...) drawn in the
// button text color of the widget they are shown on, so they follow the
// active theme and stay sharp at any size or device pixel ratio.
class TransportIconEngine : public QIconEngine
{
    public:
        enum Type {
            Play,
            Pause,
            Stop,
            Previous,
            Next,
            Upload
        };

        TransportIconEngine(const Type type, QWidget* widget = nullptr);

        static QIcon icon(const Type type, QWidget* widget = nullptr);

        // QIconEngine interface
    public:
        void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override;
        QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override;
        QPixmap scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale) override;
        QIconEngine* clone() const override;

    private:
        Type _type;
        QPointer<QWidget> _widget;

        QColor color(const QIcon::Mode mode) const;
};

#endif // TRANSPORTICONENGINE_H
