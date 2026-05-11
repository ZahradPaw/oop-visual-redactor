#pragma once

#include "stdafx.h"
#include "Observer.h"

class PaintObjectFactory;

/* Интерфейс для всех объектов отрисовки */
class PaintObject : public ObservableObject {
public:
    virtual ~PaintObject() {}

    // Методы сохранения/загрузки 
    virtual void save(QTextStream& out) = 0;
    virtual void load(QTextStream& in, PaintObjectFactory& factory) = 0;

    // Получение типа объекта
    virtual QString getType() const = 0;

    // Выделение
    virtual bool getSelected() const = 0;
    virtual void setSelected(bool selected) = 0;

    // Отрисовка
    virtual void draw(QPainter& painter) = 0;

    // Проверка попадания точки
    virtual bool containsPoint(const QPoint& point) = 0;

    // Перемещение
    virtual void move(int dx, int dy) = 0;

    // Изменение размеров
    virtual void resize(int scale) = 0;

    // Границы
    virtual QRect getBounds() const = 0;
    virtual bool checkBounds(int minX, int minY, int maxX, int maxY) = 0;
    virtual void adjustBounds(int minX, int minY, int maxX, int maxY) = 0;

    // Позиция
    virtual QPoint getPosition() const = 0;
    virtual void setPosition(const QPoint& pos) = 0;

    // Цвет
    virtual void setColor(const QColor& new_color) = 0;
};

/* Abstract Factory для объектов отрисовки */
class PaintObjectFactory {
public:
    virtual PaintObject* createObject(const QString& type) = 0;
    virtual ~PaintObjectFactory() {}
};
