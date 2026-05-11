#pragma once

#include "stdafx.h"
#include "Shape.h"

/* Класс равностороннего треугольника */
class Triangle : public Shape {
public:
	Triangle(); 
	Triangle(const QPoint& pos);
	~Triangle();

	void draw(QPainter& painter) override;
	bool containsPoint(const QPoint& point) override;
	QString getType() const override { return "Triangle"; }

	void getPoints(QPoint points[3]) const;  // получение точек треугольника
};
