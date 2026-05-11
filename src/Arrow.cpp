#include "Arrow.h"

bool Arrow::_is_processing = false;

Arrow::Arrow() 
    : _source(nullptr), _target(nullptr), _is_selected(false), _is_updating(false) {}

Arrow::Arrow(PaintObject* source, PaintObject* target)
	: _source(source), _target(target), _is_selected(false), _is_updating(false) {

    connectObservers(); 
    _updateBounds();
}

void Arrow::_updateBounds() {
    _bounds = getBounds();
    _pos = getPosition();
}

void Arrow::draw(QPainter& painter) {
    if (!_source || !_target) return;

    // Центры объектов
    QPoint sourceCenter = _source->getBounds().center();
    QPoint targetCenter = _target->getBounds().center();

    // Линия между центрами
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(sourceCenter, targetCenter);

    // Направление стрелки
    QPoint direction = targetCenter - sourceCenter;
    double angle = atan2(direction.y(), direction.x());

    // Параметры наконечника
    int arrowSize = 10;
    QPoint arrowEnd = targetCenter;

    // Точки для двух линий наконечника
    double angle1 = angle + M_PI * 5 / 6;  // 150 градусов
    double angle2 = angle - M_PI * 5 / 6;  // -150 градусов

    QPoint arrowPoint1 = QPoint(
        arrowEnd.x() + arrowSize * cos(angle1),
        arrowEnd.y() + arrowSize * sin(angle1)
    );

    QPoint arrowPoint2 = QPoint(
        arrowEnd.x() + arrowSize * cos(angle2),
        arrowEnd.y() + arrowSize * sin(angle2)
    );

    // Отрисовка наконечника
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(arrowEnd, arrowPoint1);
    painter.drawLine(arrowEnd, arrowPoint2);

    // Отрисовка рамки выделения
    if (_is_selected) {
        painter.setPen(QPen(Qt::green, 2, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(getBounds());
    }

    _last_source_pos = _source->getPosition();
}

bool Arrow::containsPoint(const QPoint& point) {
    if (!_source || !_target) return false;

    QPoint sourceCenter = _source->getBounds().center();
    QPoint targetCenter = _target->getBounds().center();

    // Расстояние от точки до линии
    QLineF line(sourceCenter, targetCenter);
    double lineLen = line.length();
    if (lineLen < 0.1) return false;

    // Проекция точки на линии
    double t = ((point.x() - sourceCenter.x()) * (targetCenter.x() - sourceCenter.x()) +
        (point.y() - sourceCenter.y()) * (targetCenter.y() - sourceCenter.y())) /
        (lineLen * lineLen);

    if (t < 0) t = 0;
    if (t > 1) t = 1;

    // Точка на линии, ближайшая к нашей точке
    QPointF nearestPoint(
        sourceCenter.x() + t * (targetCenter.x() - sourceCenter.x()),
        sourceCenter.y() + t * (targetCenter.y() - sourceCenter.y())
    );

    // Расстояние от точки до линии
    double distance = sqrt(pow(point.x() - nearestPoint.x(), 2) +
        pow(point.y() - nearestPoint.y(), 2));

    // Точка касания с отклонением в 5 пикселей
    return distance <= 5; 
}

void Arrow::move(int dx, int dy) {
    // Саму стрелку передвинуть нельзя
}

QRect Arrow::getBounds() const {
    if (!_source || !_target) return QRect(0, 0, 0, 0);

    QRect sourceBounds = _source->getBounds();
    QRect targetBounds = _target->getBounds();

    return sourceBounds.united(targetBounds);
}

bool Arrow::checkBounds(int minX, int minY, int maxX, int maxY) { return false; }

void Arrow::save(QTextStream& out) {
    if (!_source || !_target) return;

    out << getType() << " "
        << _source->getType() << " "
        << _source->getPosition().x() << " "
        << _source->getPosition().y() << " "
        << _target->getType() << " "
        << _target->getPosition().x() << " "
        << _target->getPosition().y() << "\n";
}

void Arrow::load(QTextStream& in, PaintObjectFactory& factory) {
    in >> _savedSourceType >> _savedSourcePos.rx() >> _savedSourcePos.ry();
    in >> _savedTargetType >> _savedTargetPos.rx() >> _savedTargetPos.ry();
}

void Arrow::onUpdate() {
    // Защита от рекурсии на уровне всех стрелок
    if (_is_updating || _is_processing) return;

    if (!_source || !_target) return;

    _is_updating = true;
    _is_processing = true; 

    QPoint currentPos = _source->getPosition();
    QPoint delta = currentPos - _last_source_pos;

    if (delta.x() != 0 || delta.y() != 0) {
        _target->move(delta.x(), delta.y());
    }

    _last_source_pos = currentPos;
    _updateBounds();

    _is_processing = false; 
    _is_updating = false;
}

void Arrow::connectObservers() {
    if (_source) {
        _source->addObserver(this);
    }
    if (_target) {
        _target->addObserver(this);
    }
}

void Arrow::resolveReferences(MyStorage<PaintObject>* storage) {
    // Поиск объектов по позиции и типу
    for (storage->first(); !storage->eol(); storage->next()) {
        PaintObject* obj = storage->getCurrentObject();

        if (obj->getType() == _savedSourceType &&
            obj->getPosition() == _savedSourcePos) {
            _source = obj;
        }
        if (obj->getType() == _savedTargetType &&
            obj->getPosition() == _savedTargetPos) {
            _target = obj;
        }
    }

    connectObservers(); 
    _updateBounds();
}
