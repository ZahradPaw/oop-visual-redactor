#include "Group.h"
#include "Shape.h"
#include "Circle.h"
#include "Square.h"
#include "Triangle.h"

Group::Group() {}

Group::~Group() {}

void Group::addObject(PaintObject* obj) {
    _objects.add(obj);
    _updateBounds();
}

void Group::clear() {
    _objects.clear();
}

void Group::_updateBounds() {
    if (getCount() == 0) return;

    _bounds = QRect(); 

    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _bounds = _bounds.united(_objects.getCurrentObject()->getBounds());
    }

    _pos = _bounds.center(); 
}

void Group::setSelected(bool selected) {
    _is_selected = selected;
    
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->setSelected(selected);
    }
}

void Group::draw(QPainter& painter) {
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->draw(painter);
    }

    // Общая рамка выделения всей группы
    if (_is_selected) {
        painter.setPen(QPen(Qt::red, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(_bounds);
    }
}

bool Group::containsPoint(const QPoint& point) {
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        if (_objects.getCurrentObject()->containsPoint(point)) {
            return true;
        }
    }
    return false;
}

void Group::move(int dx, int dy) {
    for (_objects.first(); !_objects.eol(); _objects.next()) {
       _objects.getCurrentObject()->move(dx, dy);
    }
    _updateBounds();
    notifyObservers();
}

QRect Group::getBounds() const {
    return _bounds;
}

bool Group::checkBounds(int minX, int minY, int maxX, int maxY) {
    if (_bounds.width() > (maxX - minX) ||
        _bounds.height() > (maxY - minY)) {
        return false;
    }

    int minCenterX = minX + _bounds.width() / 2;
    int maxCenterX = maxX - _bounds.width() / 2;
    int minCenterY = minY + _bounds.height() / 2;
    int maxCenterY = maxY - _bounds.height() / 2;

    if (_pos.x() < minCenterX || _pos.x() > maxCenterX ||
        _pos.y() < minCenterY || _pos.y() > maxCenterY) {
        return false;
    }

    return true;
}

void Group::adjustBounds(int minX, int minY, int maxX, int maxY) {
    int minCenterX = minX + _bounds.width() / 2;
    int maxCenterX = maxX - _bounds.width() / 2;
    int minCenterY = minY + _bounds.height() / 2;
    int maxCenterY = maxY - _bounds.height() / 2;

    int newX = qBound(minCenterX, _pos.x(), maxCenterX);
    int newY = qBound(minCenterY, _pos.y(), maxCenterY);

    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->move(newX - _pos.x(), newY - _pos.y());
    }

    _updateBounds();
}

void Group::resize(int scale) {
    std::vector<QPoint> rel_pos;

    // Изменение размеров дочерних объектов группы
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        PaintObject* obj = _objects.getCurrentObject();
        rel_pos.push_back(obj->getPosition() - _pos);
        obj->resize(scale);
    }

    // Перемещение объектов группы для сохранения пропорциональности
    float scaleFactor = 1.0f + scale / 50.0f;
    int i = 0;
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        PaintObject* obj = _objects.getCurrentObject();
        
        QPoint new_pos = QPoint(
            static_cast<int>(rel_pos[i].x() * scaleFactor),
            static_cast<int>(rel_pos[i].y() * scaleFactor)
        );

        i += 1;
        obj->setPosition(_pos + new_pos);
    }

    _updateBounds();
}

void Group::setPosition(const QPoint& pos) {
    int dx = pos.x() - _pos.x();
    int dy = pos.y() - _pos.y();

    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->move(dx, dy);
    }

    _updateBounds();
}

void Group::save(QTextStream& out) {
    out << "Group " << _objects.getCount() << "\n";

    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->save(out);
    }
}

void Group::load(QTextStream& in, PaintObjectFactory& factory) {
    int count;
    in >> count;

    for (int i = 0; i < count; i++) {
        QString type;
        in >> type;

        PaintObject* obj = factory.createObject(type); 

        if (obj) {
            obj->load(in, factory);
            _objects.add(obj);
        }
    }

    _updateBounds();
}

void Group::setColor(const QColor& new_color) {
    for (_objects.first(); !_objects.eol(); _objects.next()) {
        _objects.getCurrentObject()->setColor(new_color);
    }
}
