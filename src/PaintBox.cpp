#include "PaintBox.h"

PaintBox::PaintBox(QWidget* parent) 
	: QWidget(parent), _current_shape_type(ShapeType::CircleShape) {
	// Белый фон
	setAutoFillBackground(true);
	QPalette pal = palette();
	pal.setColor(QPalette::Window, Qt::white);
	setPalette(pal);
}

std::vector<PaintObject*> PaintBox::getSelected() {
	std::vector<PaintObject*> result;
	// Выделение всех объектов, кроме стрелок
	for (_container.first(); !_container.eol(); _container.next()) {
		PaintObject* obj = _container.getCurrentObject();

		if (obj->getSelected() && !dynamic_cast<Arrow*>(obj))
			result.push_back(obj);
	}
	return result;
}

void PaintBox::deleteSelected() {
	if (_container.getCount() == 0)
		return;

	std::vector<PaintObject*> selected;

	for (_container.first(); !_container.eol(); _container.next()) {
		PaintObject* obj = _container.getCurrentObject();
		Arrow* arrow = dynamic_cast<Arrow*>(_container.getCurrentObject());

		// Удаление стрелки, если она выделена, или если один из объектов на концах стрелки удален
		if (arrow && (arrow->getSelected() 
			|| arrow->getSource()->getSelected() 
			|| arrow->getTarget()->getSelected())) {
			Command* cmd = new DeleteArrowCommand(&_container, arrow);
			_command_manager.execute(cmd);
		}
		else if (obj->getSelected()) {
			selected.push_back(obj);
		}
	}

	// Удаление всех выделенных объектов
	if (selected.size()) {
		Command* cmd = new DeleteShapeCommand(&_container, selected);
		_command_manager.execute(cmd);
	}

	// Выделение последней добавленной фигуры 
	if (_container.getCount() != 0)
		_container.getLastObject()->setSelected(true);

	update();
}

void PaintBox::groupSelected() {
	if (getSelectedCount() < 2) return;

	std::vector<PaintObject*> selected = getSelected();
	Group* newGroup = new Group();
	Command* cmd = new GroupCommand(&_container, newGroup, selected);
	_command_manager.execute(cmd);

	newGroup->setSelected(true);
	update();
}

void PaintBox::ungroupSelected() {
	std::vector<Group*> selected_groups;

	for (_container.first(); !_container.eol(); _container.next()) {
		Group* group = dynamic_cast<Group*>(_container.getCurrentObject());
		Arrow* arrow = dynamic_cast<Arrow*>(_container.getCurrentObject());

		// Удаление стрелки, если группа, с которой она соединена, разгруппирована
		if (arrow && (
			(dynamic_cast<Group*>(arrow->getSource()) && arrow->getSource()->getSelected())
			|| 
			(dynamic_cast<Group*>(arrow->getTarget()) && arrow->getTarget()->getSelected())
			)) {
			Command* cmd = new DeleteArrowCommand(&_container, arrow);
			_command_manager.execute(cmd);
		}
		else if (group && group->getSelected()) {
			selected_groups.push_back(group);
		}
	}

	if (selected_groups.empty()) return;

	// Разгруппировка каждой выбранной группы
	for (auto group : selected_groups) {
		Command* cmd = new UngroupCommand(&_container, group);
		_command_manager.execute(cmd);
	}

	update();
}

void PaintBox::resizeSelected(QKeyEvent* event) {
	std::vector<PaintObject*> resizable_objects;
	int scale = 0;

	// Отбор объектов, у которых можно изменить размер
	for (_container.first(); !_container.eol(); _container.next()) {
		PaintObject* obj = _container.getCurrentObject();

		if (obj->getSelected()) {

			// Проверка выхода за границы объекта при увеличении
			if (event->key() == Qt::Key_Plus) {
				scale = 2;
				obj->resize(scale);

				if (obj->checkBounds(0, 0, width(), height()))
					resizable_objects.push_back(obj);

				obj->resize(-scale);
			}
			else {
				scale = -2;
				resizable_objects.push_back(obj);
			}
		}
	}

	if (!resizable_objects.empty()) {
		Command* cmd = new ResizeCommand(resizable_objects, scale);
		_command_manager.execute(cmd);
	}

	update();
}

void PaintBox::changeColorSelected() {
	QColor color = QColorDialog::getColor(Qt::blue, this, QString("Выберите цвет"));
	if (!color.isValid()) return;

	std::vector<PaintObject*> selected = getSelected();

	if (!selected.empty()) {
		Command* cmd = new ColorChangeCommand(selected, color);
		_command_manager.execute(cmd);
	}

	update();
}

void PaintBox::moveSelected(QKeyEvent* event) {
	int dx = 0, dy = 0;

	switch (event->key()) {
	case Qt::Key_Left:  dx = -5; break;
	case Qt::Key_Right: dx = 5; break;
	case Qt::Key_Up:    dy = -5; break;
	case Qt::Key_Down:  dy = 5; break;
	default: return;
	}

	std::vector<PaintObject*> movable_objects;

	// Отбор объектов, которые можно передвинуть
	for (_container.first(); !_container.eol(); _container.next()) {
		PaintObject* obj = _container.getCurrentObject();

		// Проверка выхода объекта за границы при передвижении
		if (obj->getSelected()) {
			obj->move(dx, dy);

			if (obj->checkBounds(0, 0, width(), height())) 
				movable_objects.push_back(obj);
			
			obj->move(-dx, -dy); 
		}
	}

	if (!movable_objects.empty()) {
		Command* cmd = new MoveCommand(movable_objects, dx, dy);
		_command_manager.execute(cmd);
	}

	update();
}

void PaintBox::clearCanvas() {
	_container.clear(); 
	_command_manager.clear();
	update(); 
}

void PaintBox::addArrow(PaintObject* source, PaintObject* target) {
	if (!source || !target || source == target) return;

	// Нельзя создавать стрелки между стрелками
	if (dynamic_cast<Arrow*>(source) || dynamic_cast<Arrow*>(target))
		return;

	// Проверка существования стрелки между объектами
	for (_container.first(); !_container.eol(); _container.next()) {
		Arrow* existingArrow = dynamic_cast<Arrow*>(_container.getCurrentObject());
		if (existingArrow &&
			((existingArrow->getSource() == source && existingArrow->getTarget() == target) ||
				(existingArrow->getSource() == target && existingArrow->getTarget() == source))) 
			return; 	
	}

	Command* cmd = new AddArrowCommand(&_container, source, target);
	_command_manager.execute(cmd);

	update();
}

void PaintBox::creatingArrow() {
	if (_container.getCount() < 2) return;

	for (_container.rfirst(); !_container.reol(); _container.rnext()) {
		PaintObject* obj = _container.getCurrentRightObject();
		if (obj->containsPoint(_mouse_pos)) {
			if (!_selected_for_arrow) {
				// Выделение исходного объекта для стрелки
				_selected_for_arrow = obj;
				obj->setSelected(true);
			}
			else {
				// Соединение с целевым объектом стрелки
				addArrow(_selected_for_arrow, obj);
				_selected_for_arrow->setSelected(false);
				_selected_for_arrow = nullptr;
			}
			return;
		}
	}

	// Если нет объекта под курсором, режим сбрасывается
	if (_selected_for_arrow) {
		_selected_for_arrow->setSelected(false);
		_selected_for_arrow = nullptr;
	}
}

void PaintBox::createNewShape() {
	Shape* new_shape = nullptr;

	if (_current_shape_type == ShapeType::CircleShape)
		new_shape = new Circle(_mouse_pos);
	else if (_current_shape_type == ShapeType::SquareShape)
		new_shape = new Square(_mouse_pos);
	else if (_current_shape_type == ShapeType::TriangleShape)
		new_shape = new Triangle(_mouse_pos);

	if (new_shape != nullptr) {
		new_shape->setSelected(true);
		new_shape->adjustBounds(0, 0, width(), height());

		Command* cmd = new AddShapeCommand(&_container, new_shape);
		_command_manager.execute(cmd);
	}
}

void PaintBox::saveToFile(const QString& filename) {
	_container.saveToFile(filename);
}

void PaintBox::loadFromFile(const QString& filename) {
	clearCanvas();
	_container.loadFromFile(filename, _factory);

	// Загрузка для стрелок целевого и исходного объектов
	for (_container.first(); !_container.eol(); _container.next()) {
		Arrow* arrow = dynamic_cast<Arrow*>(_container.getCurrentObject());
		if (arrow) {
			arrow->resolveReferences(&_container);
		}
	}

	update();
}

void PaintBox::undo() {
	_command_manager.undo(); 
	update();
}

void PaintBox::redo() {
	_command_manager.redo();
	update();
}

void PaintBox::setCurrentShapeType(const ShapeType& shape_type) {
	_current_shape_type = shape_type; 
}

void PaintBox::setArrowMode(bool state) {
	_is_arrow_mode = state; 
}

int PaintBox::getSelectedCount() {
	return getSelected().size();
}

void PaintBox::mousePressEvent(QMouseEvent* event) {
	// Действия при нажатии ЛКМ
	if (event->button() != Qt::MouseButton::LeftButton)
		return;

	_mouse_pos = event->pos();

	// Режим создания стрелки (Ctrl+Shift+ЛКМ)
	if (_is_arrow_mode ||
		(event->modifiers() & Qt::KeyboardModifier::ControlModifier &&
		event->modifiers() & Qt::KeyboardModifier::ShiftModifier)) {
		creatingArrow(); 
		update();
		return;
	}

	// Выделение при зажатом ctrl
	if (event->modifiers() & Qt::KeyboardModifier::ControlModifier) {
		for (_container.rfirst(); !_container.reol(); _container.rnext()) {
			PaintObject* obj = _container.getCurrentRightObject();

			if (obj->containsPoint(_mouse_pos)) {
				obj->setSelected(true);
				break;
			}
		}
		_container.update();
		update();
		return;
	}

	bool is_create_new = true;

	// Отмена выделения
	for (_container.first(); !_container.eol(); _container.next())
		_container.getCurrentObject()->setSelected(false);

	// Выделение первого объекта в точке нажатия
	for (_container.rfirst(); !_container.reol(); _container.rnext()) {
		PaintObject* obj = _container.getCurrentRightObject();

		if (obj->containsPoint(_mouse_pos)) {
			obj->setSelected(true);
			is_create_new = false;
			break;
		}
	}

	// Создание новой фигуры, если в точке нажатия пусто
	if (is_create_new) {
		createNewShape();
	}

	_container.update();
	update();
}

void PaintBox::paintEvent(QPaintEvent* event) {
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing);
	
	// Отрисовка фигур
	for (_container.first(); !_container.eol(); _container.next()) {
		_container.getCurrentObject()->draw(painter);
		_container.getCurrentObject()->adjustBounds(0, 0, width(), height());
	}
	_container.update();

	// Отрисовка рамки
	painter.setPen(QPen(Qt::gray, 2));
	painter.setBrush(Qt::NoBrush);
	painter.drawRect(rect().adjusted(1, 1, -2, -2));
}

void PaintBox::keyPressEvent(QKeyEvent* event) {
	if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
		deleteSelected();
	}
	else if (event->modifiers() & Qt::KeyboardModifier::ControlModifier) {
		if (event->key() == Qt::Key_Z) {
			undo();
		}
		else if (event->key() == Qt::Key_Y) {
			redo();
		}
		else if (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Minus) {
			resizeSelected(event);
		}
	}
	else if (event->key() == Qt::Key_G) {
		groupSelected();
	}
	else if (event->key() == Qt::Key_U) {
		ungroupSelected(); 
	}
	else if (event->key() == Qt::Key_C) {
		changeColorSelected();
	}
	else {
		moveSelected(event); 
	}
}

void PaintBox::resizeEvent(QResizeEvent* event) {
	// Обновление содержимого для проверки выхода за границы
	update();
}
