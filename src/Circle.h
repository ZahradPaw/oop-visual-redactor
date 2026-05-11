#pragma once

#include "stdafx.h"
#include "Shape.h"

/* Класс круга */
class Circle : public Shape {
public:
	Circle(); 
	Circle(const QPoint& pos);
	~Circle();

	void draw(QPainter& painter) override; 
	bool containsPoint(const QPoint& point) override; 
	QString getType() const override { return "Circle"; }
};
