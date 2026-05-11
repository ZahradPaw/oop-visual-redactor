#include "Triangle.h"

Triangle::Triangle() : Shape() {}

Triangle::Triangle(const QPoint& pos) : Shape(pos) {}

Triangle::~Triangle() {}

void Triangle::draw(QPainter& painter) {
    QPoint points[3];
    getPoints(points);

    painter.setBrush(_color);
    painter.setPen(QPen(Qt::black, 1));
    painter.drawPolygon(points, 3);

    drawSelection(painter);
}

bool Triangle::containsPoint(const QPoint& point) {
    QPoint points[3];
    getPoints(points);

    auto cross = [](const QPoint& a, const QPoint& b, const QPoint& c) {
        return (b.x() - a.x()) * (c.y() - a.y()) - (b.y() - a.y()) * (c.x() - a.x());
    };

    bool b1 = cross(point, points[0], points[1]) >= 0;
    bool b2 = cross(point, points[1], points[2]) >= 0;
    bool b3 = cross(point, points[2], points[0]) >= 0;

    return (b1 == b2) && (b2 == b3);
}

void Triangle::getPoints(QPoint points[3]) const {
    points[0] = QPoint(_pos.x(), _pos.y() - _size / 2);
    points[1] = QPoint(_pos.x() - _size / 2, _pos.y() + _size / 2);
    points[2] = QPoint(_pos.x() + _size / 2, _pos.y() + _size / 2);
}
