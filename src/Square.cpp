#include "Square.h"

Square::Square() : Shape() {}

Square::Square(const QPoint& pos) : Shape(pos) {}

Square::~Square() {}

void Square::draw(QPainter& painter) {
    painter.setBrush(_color);
    painter.setPen(QPen(Qt::black, 1));
    painter.drawRect(_pos.x() - _size / 2, _pos.y() - _size / 2, _size, _size);

    drawSelection(painter);
}

bool Square::containsPoint(const QPoint& point) {
    int half = _size / 2;
    return (point.x() >= _pos.x() - half && point.x() <= _pos.x() + half &&
        point.y() >= _pos.y() - half && point.y() <= _pos.y() + half);
}
