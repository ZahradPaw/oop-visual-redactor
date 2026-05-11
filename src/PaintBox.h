#pragma once 

#include "stdafx.h"
#include "PaintObject.h"
#include "Circle.h"
#include "Square.h"
#include "Triangle.h"
#include "Group.h"
#include "MyStorage.h"
#include "Commands.h"
#include "MyPaintObjectFactory.h"

/* Класс поля для рисования */
class PaintBox : public QWidget {
	Q_OBJECT

public:
	explicit PaintBox(QWidget* parent = nullptr);
	~PaintBox() {};

	std::vector<PaintObject*> getSelected();  // получение списка выделенных объектов
	void deleteSelected();  // удаление выделенных объектов
	void groupSelected();  // группировка выделенных объектов
	void ungroupSelected();  // разгруппировка выделенных объектов
	void resizeSelected(QKeyEvent* event);  // изменение размеров выделенных объектов
	void changeColorSelected();  // изменения цвета выделенных объектов
	void moveSelected(QKeyEvent* event);  // перемещение выделенных объектов
	void clearCanvas();  // очистить поле
	void addArrow(PaintObject* source, PaintObject* target);  // создание стрелки между объектами
	void creatingArrow();  // режим создания стрелки
	void createNewShape();  // создание новой фигуры

	// Сохранение и загрузка
	void saveToFile(const QString& filename);
	void loadFromFile(const QString& filename);

	// Отмена и повтор действия
	void undo();
	void redo();
	bool canUndo() const { return _command_manager.canUndo(); }
	bool canRedo() const { return _command_manager.canRedo(); }

	// Типы фигур
	enum ShapeType { 
		CircleShape, 
		SquareShape,
		TriangleShape
	};

	void setCurrentShapeType(const ShapeType& shape_type);  // установка текущего типа фигуры
	void setArrowMode(bool state);  // установка режима создания стрелки

	int getSelectedCount();  // кол-во выделенных объектов
	MyStorage<PaintObject>* getStorage() { return &_container; }

protected:
	void mousePressEvent(QMouseEvent* event) override;
	void paintEvent(QPaintEvent* event) override;
	void keyPressEvent(QKeyEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;

private:
	MyStorage<PaintObject> _container;  // контейнер с фигурами
	bool _is_ctrl_pressed = false;  // флаг зажатия ctrl
	QPixmap _canvas;  // поле для отрисовки 
	QPoint _mouse_pos;  // координты нажатия мыши
	ShapeType _current_shape_type;  // текущий выбранный тип фигуры
	CommandManager _command_manager;  // менеджер команд
	MyPaintObjectFactory _factory;  // фабрика объектов отрисовки
	PaintObject* _selected_for_arrow = nullptr;  // выбранный объект для создания стрелки
	bool _is_arrow_mode = false;  // режим создания стрелки
};
