#pragma once

#include "stdafx.h"
#include "PaintObject.h"

/* Абстрактный класс геом. фигур */
class Shape : public PaintObject {
protected:
	QPoint _pos;  // позиция 
	QColor _color;  // цвет
	int _size;  // размер (длина стороны)
	bool _is_selected = false;  // выделение

public:
	Shape();
	Shape(const QPoint& pos);
	virtual ~Shape();

	// Реализация PaintObject 
	bool getSelected() const override { return _is_selected; }
	void setSelected(bool state) override { _is_selected = state; }
	void move(int dx, int dy) override;
	QRect getBounds() const override;
	bool checkBounds(int minX, int minY, int maxX, int maxY) override;
	void adjustBounds(int minX, int minY, int maxX, int maxY) override;
	void resize(int scale) override;
	QPoint getPosition() const override { return _pos; }
	void setPosition(const QPoint& pos) override { _pos = pos; }
	void save(QTextStream& out) override;
	void load(QTextStream& in, PaintObjectFactory& factory) override;
	void setColor(const QColor& new_color) override { _color = new_color; }

	QColor getColor() const { return _color; }  // получение цвета
	void drawSelection(QPainter& painter) const;  // отрисовка рамки выделения

	// Размер
	void setSize(const int size);
	int getSize() const { return _size; }
};
