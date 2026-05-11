#include "Shape.h"

Shape::Shape() 
    : PaintObject(), _pos(0, 0), _color(Qt::blue), _size(50), _is_selected(false) {}

Shape::Shape(const QPoint& pos) 
    : PaintObject(), _pos(pos), _color(Qt::blue), _size(50), _is_selected(false) {}

Shape::~Shape() {}

void Shape::move(int dx, int dy) {
    _pos.rx() += dx;
    _pos.ry() += dy;
    notifyObservers();
}

void Shape::resize(int scale) {
    _size += scale;
    if (_size < 1) {
        _size = 1;
        return;
    }
}

QRect Shape::getBounds() const {
    int half = _size / 2;
    return QRect(_pos.x() - half, _pos.y() - half, _size, _size);
}

bool Shape::checkBounds(int minX, int minY, int maxX, int maxY) {
    QRect bounds = getBounds();

    if (bounds.width() > (maxX - minX) || 
        bounds.height() > (maxY - minY)) {
        return false;  
    }

    int minCenterX = minX + bounds.width() / 2;
    int maxCenterX = maxX - bounds.width() / 2;
    int minCenterY = minY + bounds.height() / 2;
    int maxCenterY = maxY - bounds.height() / 2;

    if (_pos.x() < minCenterX || _pos.x() > maxCenterX ||
        _pos.y() < minCenterY || _pos.y() > maxCenterY) {
        return false;  
    }

    return true;
}

void Shape::adjustBounds(int minX, int minY, int maxX, int maxY) {
    QRect bounds = getBounds();

    int minCenterX = minX + bounds.width() / 2;
    int maxCenterX = maxX - bounds.width() / 2;
    int minCenterY = minY + bounds.height() / 2;
    int maxCenterY = maxY - bounds.height() / 2;

    if (minCenterX > maxCenterX)
        minCenterX = maxCenterX;
    if (minCenterY > maxCenterY)
        minCenterY = maxCenterY;

    _pos.setX(qBound(minCenterX, _pos.x(), maxCenterX));
    _pos.setY(qBound(minCenterY, _pos.y(), maxCenterY));
}

void Shape::save(QTextStream& out) {
    out << getType() << " "
        << _pos.x() << " "
        << _pos.y() << " "
        << _size << " "
        << _color.red() << " "
        << _color.green() << " "
        << _color.blue() << "\n";
}

void Shape::load(QTextStream& in, PaintObjectFactory& factory) {
    int x, y, size, r, g, b;
    in >> x >> y >> size >> r >> g >> b;

    _pos = QPoint(x, y);
    _size = size;
    _color = QColor(r, g, b);
}

void Shape::drawSelection(QPainter& painter) const {
    if (_is_selected) {
        QRect bounds = getBounds();
        painter.setPen(QPen(Qt::black, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(bounds);
    }
}

void Shape::setSize(const int size) {
    _size = size; 
}
