#pragma once

#include "stdafx.h"
#include "PaintObject.h"
#include "Circle.h"
#include "Square.h"
#include "Triangle.h"
#include "Group.h"
#include "Arrow.h"

/* Реализация фабрики для создания объектов отрисовки */
class MyPaintObjectFactory : public PaintObjectFactory {
public:
    PaintObject* createObject(const QString& type) override {
		PaintObject* obj = nullptr;

		if (type == "Circle") {
			obj = new Circle();
		}
		else if (type == "Square") {
			obj = new Square();
		}
		else if (type == "Triangle") {
			obj = new Triangle();
		}
		else if (type == "Group") {
			obj = new Group();
		}
		else if (type == "Arrow") {
			obj = new Arrow();
		}

		return obj;
    }
};
