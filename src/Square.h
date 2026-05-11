#pragma once

#include "stdafx.h"
#include "Shape.h"

/* Класс квадрата */
class Square : public Shape {
public:
	Square();
	Square(const QPoint& pos);
	~Square();

	void draw(QPainter& painter) override;
	bool containsPoint(const QPoint& point) override;
	QString getType() const override { return "Square"; }
};
