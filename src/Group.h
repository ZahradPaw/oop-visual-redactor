#pragma once

#include "stdafx.h"
#include "PaintObject.h"
#include "MyStorage.h"

/* Класс группы объектов */
class Group : public PaintObject {
private:
    MyStorage<PaintObject> _objects;  // дочерние объекты 
    bool _is_selected = false;  // выделение
    QPoint _pos;  // позиция
    QRect _bounds;  // границы группы

    void _updateBounds();  // обновление границ группы

public:
    Group();
    ~Group();

    // Реализация методов
    bool getSelected() const override { return _is_selected; }
    void setSelected(bool selected) override;
    void draw(QPainter& painter) override;
    bool containsPoint(const QPoint& point) override;
    void move(int dx, int dy) override;
    QRect getBounds() const override;
    bool checkBounds(int minX, int minY, int maxX, int maxY) override;
    void adjustBounds(int minX, int minY, int maxX, int maxY) override;
    void resize(int scale) override;
    QPoint getPosition() const override { return _pos; }
    void setPosition(const QPoint& pos) override;
    void save(QTextStream& out) override;
    void load(QTextStream& in, PaintObjectFactory& factory) override;
    QString getType() const override { return "Group"; }
    void setColor(const QColor& new_color) override;

    void addObject(PaintObject* obj);  // добавление объекта в группу
    int getCount() const { return _objects.getCount(); }  // кол-во объектов
    void clear();  // удаление всех элементов из контейнера

    // Получение всех дочерних объектов для итерации
    void firstChild() { _objects.first(); }
    void nextChild() { _objects.next(); }
    bool eol() const { return _objects.eol(); }
    PaintObject* getCurrentChild() const { return _objects.getCurrentObject(); }
    PaintObject* extractCurrentChild() { return _objects.extractCurrentObject(); }
};
