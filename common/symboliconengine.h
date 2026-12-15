#ifndef SYMBOLICONENGINE_H
#define SYMBOLICONENGINE_H

#include <QIconEngine>
#include <QPainter>
#include <QPointer>
#include <QWidget>

// Vector icons for general-purpose buttons (arrows, add, remove, open), drawn with
// rounded strokes in the button text color of the widget they are shown on,
// so they follow the active theme and stay sharp at any size or device pixel
// ratio. They match the style of TransportIconEngine's Upload icon.
class SymbolIconEngine : public QIconEngine
{
    public:
        enum Type {
            ArrowUp,
            ArrowDown,
            ArrowLeft,
            ArrowRight,
            Plus,
            Minus,
            Folder
        };

        SymbolIconEngine(const Type type, QWidget* widget = nullptr);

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

#endif // SYMBOLICONENGINE_H
