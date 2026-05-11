#include "Circle.h"

Circle::Circle() : Shape() {}

Circle::Circle(const QPoint& pos) : Shape(pos) {}

Circle::~Circle() {}

void Circle::draw(QPainter& painter) {
    painter.setBrush(_color);
    painter.setPen(QPen(Qt::black, 1));
    painter.drawEllipse(_pos, _size / 2, _size / 2);

    drawSelection(painter);
}

bool Circle::containsPoint(const QPoint& point) {
    int dx = point.x() - _pos.x();
    int dy = point.y() - _pos.y();
    int radius = _size / 2;
    return (dx * dx + dy * dy) <= (radius * radius);
}
