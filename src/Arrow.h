#pragma once

#include "stdafx.h"
#include "PaintObject.h"
#include "Observer.h"
#include "MyStorage.h"

/* Класс стрелки, соединяющей два объекта */
class Arrow : public PaintObject, public Observer {
private:
    PaintObject* _source;  // исходный объект (от кого стрелка)
    PaintObject* _target;  // целевой объект (к кому стрелка)
    QPoint _last_source_pos;  // позиция целевого объекта
    bool _is_selected;  // выделение
    bool _is_updating;  // обновление
    QPoint _pos;  // позиция
    QRect _bounds;  // границы связки
    static bool _is_processing;  // флаг обновления в цепочке стрелок

    // Данные исходного и целевого объекта для загрузки
    QPoint _savedSourcePos{};
    QPoint _savedTargetPos{};
    QString _savedSourceType{};
    QString _savedTargetType{};

    void _updateBounds();  // обновление границ

public:
    Arrow(); 
    Arrow(PaintObject* source, PaintObject* target);
    ~Arrow() {}

    // Реализация PaintObject
    bool getSelected() const override { return _is_selected; }
    void setSelected(bool selected) override { _is_selected = selected; }
    void draw(QPainter& painter) override;
    bool containsPoint(const QPoint& point) override;
    void move(int dx, int dy) override;
    void resize(int scale) override {}
    QRect getBounds() const override;
    bool checkBounds(int minX, int minY, int maxX, int maxY) override;
    void adjustBounds(int minX, int minY, int maxX, int maxY) override {}
    QPoint getPosition() const override { return getBounds().center(); }
    void setPosition(const QPoint& pos) override {}
    void save(QTextStream& out) override;
    void load(QTextStream& in, PaintObjectFactory& factory) override;
    QString getType() const override { return "Arrow"; }
    void setColor(const QColor& new_color) override {}

    // Реализация Observer
    void onUpdate() override;

    void connectObservers();  // подписка на исходный и целевой объекты 

    // Загрузка исходного и целевого объектов
    void resolveReferences(MyStorage<PaintObject>* storage);  

    // Методы для исходного и целевого объектов
    PaintObject* getSource() const { return _source; }
    PaintObject* getTarget() const { return _target; }
    void setSource(PaintObject* source) { _source = source; }
    void setTarget(PaintObject* target) { _target = target; }
};
