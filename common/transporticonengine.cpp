#include "transporticonengine.h"

#include <QApplication>
#include <QPainterPath>

TransportIconEngine::TransportIconEngine(const Type type, QWidget* widget)
    : _type(type)
    , _widget(widget)
{

}

QIcon TransportIconEngine::icon(const Type type, QWidget* widget)
{
    return QIcon(new TransportIconEngine(type, widget));
}

QColor TransportIconEngine::color(const QIcon::Mode mode) const
{
    const QPalette palette = _widget ? _widget->palette() : QApplication::palette();
    const QPalette::ColorGroup group = mode == QIcon::Disabled ? QPalette::Disabled : QPalette::Active;

    return palette.color(group, QPalette::ButtonText);
}

void TransportIconEngine::paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    // Shapes are designed on a 16x16 grid, centered in the target rect.
    const qreal side = qMin(rect.width(), rect.height());
    painter->translate(rect.x() + (rect.width() - side) / 2.0, rect.y() + (rect.height() - side) / 2.0);
    painter->scale(side / 16.0, side / 16.0);

    const QColor c = color(mode);

    // Filled shapes get a thin stroke in the same color with round joins,
    // which softens their corners.
    QPen softPen(c, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

    auto triangle = [](const QPointF& a, const QPointF& b, const QPointF& c) {
        QPainterPath path;
        path.moveTo(a);
        path.lineTo(b);
        path.lineTo(c);
        path.closeSubpath();
        return path;
    };

    QPainterPath path;

    switch (_type) {
        case Play:
            path = triangle(QPointF(5.0, 3.5), QPointF(12.5, 8.0), QPointF(5.0, 12.5));
            break;
        case Pause:
            path.addRoundedRect(QRectF(4.25, 3.75, 2.5, 8.5), 0.5, 0.5);
            path.addRoundedRect(QRectF(9.25, 3.75, 2.5, 8.5), 0.5, 0.5);
            break;
        case Stop:
            path.addRoundedRect(QRectF(4.25, 4.25, 7.5, 7.5), 1.0, 1.0);
            break;
        case Previous:
            path.addRoundedRect(QRectF(3.75, 4.0, 1.75, 8.0), 0.5, 0.5);
            path.addPath(triangle(QPointF(12.25, 4.25), QPointF(7.0, 8.0), QPointF(12.25, 11.75)));
            break;
        case Next:
            path.addRoundedRect(QRectF(10.5, 4.0, 1.75, 8.0), 0.5, 0.5);
            path.addPath(triangle(QPointF(3.75, 4.25), QPointF(9.0, 8.0), QPointF(3.75, 11.75)));
            break;
        case Upload: {
            // Outline icon: an arrow rising out of a tray.
            QPen linePen(c, 1.75, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            painter->setPen(linePen);
            painter->setBrush(Qt::NoBrush);

            painter->drawLine(QPointF(8.0, 10.0), QPointF(8.0, 3.0));
            painter->drawPolyline(QPolygonF({ QPointF(4.75, 6.25), QPointF(8.0, 3.0), QPointF(11.25, 6.25) }));
            painter->drawPolyline(QPolygonF({ QPointF(3.0, 10.5), QPointF(3.0, 13.0), QPointF(13.0, 13.0), QPointF(13.0, 10.5) }));

            painter->restore();
            return;
        }
    }

    painter->setPen(softPen);
    painter->setBrush(c);
    painter->drawPath(path);

    painter->restore();
}

QPixmap TransportIconEngine::pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state)
{
    return scaledPixmap(size, mode, state, 1.0);
}

QPixmap TransportIconEngine::scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale)
{
    QPixmap pixmap(size * scale);
    pixmap.setDevicePixelRatio(scale);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    paint(&painter, QRect(QPoint(), size), mode, state);

    return pixmap;
}

QIconEngine* TransportIconEngine::clone() const
{
    return new TransportIconEngine(*this);
}
