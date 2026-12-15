#include "symboliconengine.h"

#include <QPainterPath>

#include <QApplication>

SymbolIconEngine::SymbolIconEngine(const Type type, QWidget* widget)
    : _type(type)
    , _widget(widget)
{

}

QIcon SymbolIconEngine::icon(const Type type, QWidget* widget)
{
    return QIcon(new SymbolIconEngine(type, widget));
}

QColor SymbolIconEngine::color(const QIcon::Mode mode) const
{
    const QPalette palette = _widget ? _widget->palette() : QApplication::palette();
    const QPalette::ColorGroup group = mode == QIcon::Disabled ? QPalette::Disabled : QPalette::Active;

    return palette.color(group, QPalette::ButtonText);
}

void SymbolIconEngine::paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);

    // Shapes are designed on a 16x16 grid, centered in the target rect.
    const qreal side = qMin(rect.width(), rect.height());
    painter->translate(rect.x() + (rect.width() - side) / 2.0, rect.y() + (rect.height() - side) / 2.0);
    painter->scale(side / 16.0, side / 16.0);

    painter->setPen(QPen(color(mode), 1.75, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter->setBrush(Qt::NoBrush);

    switch (_type) {
        case ArrowUp:
            painter->drawLine(QPointF(8.0, 12.5), QPointF(8.0, 3.5));
            painter->drawPolyline(QPolygonF({ QPointF(4.0, 7.5), QPointF(8.0, 3.5), QPointF(12.0, 7.5) }));
            break;
        case ArrowDown:
            painter->drawLine(QPointF(8.0, 3.5), QPointF(8.0, 12.5));
            painter->drawPolyline(QPolygonF({ QPointF(4.0, 8.5), QPointF(8.0, 12.5), QPointF(12.0, 8.5) }));
            break;
        case ArrowLeft:
            painter->drawLine(QPointF(12.5, 8.0), QPointF(3.5, 8.0));
            painter->drawPolyline(QPolygonF({ QPointF(7.5, 4.0), QPointF(3.5, 8.0), QPointF(7.5, 12.0) }));
            break;
        case ArrowRight:
            painter->drawLine(QPointF(3.5, 8.0), QPointF(12.5, 8.0));
            painter->drawPolyline(QPolygonF({ QPointF(8.5, 4.0), QPointF(12.5, 8.0), QPointF(8.5, 12.0) }));
            break;
        case Plus:
            painter->drawLine(QPointF(8.0, 3.5), QPointF(8.0, 12.5));
            painter->drawLine(QPointF(3.5, 8.0), QPointF(12.5, 8.0));
            break;
        case Minus:
            painter->drawLine(QPointF(3.5, 8.0), QPointF(12.5, 8.0));
            break;
        case Folder: {
            // Outline folder with a tab on the top left.
            QPainterPath path;
            path.moveTo(2.5, 12.0);
            path.lineTo(2.5, 4.5);
            path.quadTo(2.5, 3.5, 3.5, 3.5);
            path.lineTo(6.25, 3.5);
            path.lineTo(7.75, 5.0);
            path.lineTo(12.5, 5.0);
            path.quadTo(13.5, 5.0, 13.5, 6.0);
            path.lineTo(13.5, 12.0);
            path.quadTo(13.5, 13.0, 12.5, 13.0);
            path.lineTo(3.5, 13.0);
            path.quadTo(2.5, 13.0, 2.5, 12.0);
            path.closeSubpath();
            painter->drawPath(path);
            painter->drawLine(QPointF(2.5, 7.0), QPointF(13.5, 7.0));
            break;
        }
    }

    painter->restore();
}

QPixmap SymbolIconEngine::pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state)
{
    return scaledPixmap(size, mode, state, 1.0);
}

QPixmap SymbolIconEngine::scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale)
{
    QPixmap pixmap(size * scale);
    pixmap.setDevicePixelRatio(scale);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    paint(&painter, QRect(QPoint(), size), mode, state);

    return pixmap;
}

QIconEngine* SymbolIconEngine::clone() const
{
    return new SymbolIconEngine(*this);
}
