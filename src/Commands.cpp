#include "Commands.h"

// CommandManager

CommandManager::~CommandManager() {
	clear();
}

void CommandManager::execute(Command* cmd) {
    if (!cmd) return;
    
    cmd->execute();
    _history.push_back(cmd);

    // Очистка отмененных действий
    for (auto redo_cmd : _redo_history) 
        delete redo_cmd;
    _redo_history.clear();

    // Ограничение истории (удаление первой команды в истории)
    if (_history.size() > MAX_HISTORY_SIZE) {
        delete _history.front();
        _history.erase(_history.begin());
    }
}

void CommandManager::undo() {
    if (_history.empty()) return;

    Command* cmd = _history.back();
    _history.pop_back();
    cmd->undo();
    _redo_history.push_back(cmd);
}

void CommandManager::redo() {
    if (_redo_history.empty()) return;

    Command* cmd = _redo_history.back();
    _redo_history.pop_back();
    cmd->execute();
    _history.push_back(cmd);
}

void CommandManager::clear() {
    for (auto cmd : _history) 
        delete cmd;
    for (auto cmd : _redo_history) 
        delete cmd;

    _history.clear();
    _redo_history.clear();
}

QString CommandManager::getUndoDescription() const {
    if (_history.empty()) return QString();
    return _history.back()->getDescription();
}

QString CommandManager::getRedoDescription() const {
    if (_redo_history.empty()) return QString();
    return _redo_history.back()->getDescription();
}

// AddShapeCommand 

AddShapeCommand::AddShapeCommand(
    MyStorage<PaintObject>* storage, 
    PaintObject* shape)
    : _storage(storage), _shape(shape), _executed(false) {}

AddShapeCommand::~AddShapeCommand() {
    if (!_executed) 
        delete _shape;
}

void AddShapeCommand::execute() {
    if (!_executed) {
        _storage->add(_shape);
        _executed = true;
    }
}

void AddShapeCommand::undo() {
    if (_executed) {
        // Удаление добавленного объекта
        for (_storage->first(); !_storage->eol(); _storage->next()) {
            if (_storage->getCurrentObject() == _shape) {
                _storage->extractCurrentObject();
                break;
            }
        }
        _executed = false;
    }
}

QString AddShapeCommand::getDescription() const {
    return "Add " + _shape->getType();
}

// DeleteShapeCommand

DeleteShapeCommand::DeleteShapeCommand(
    MyStorage<PaintObject>* storage, 
    const std::vector<PaintObject*>& shapes) 
    : _storage(storage), _deleted_shapes(shapes), _executed(false) {

    // Запись удаляемых объектов и их индексов
    int index = 0;
    for (_storage->first(); !_storage->eol(); _storage->next()) {
        PaintObject* obj = _storage->getCurrentObject();

        if (std::find(shapes.begin(), shapes.end(), obj) != shapes.end())
            _deleted_indices.push_back(index++);
    }
}

DeleteShapeCommand::~DeleteShapeCommand() {
    if (_executed) {
        for (auto shape : _deleted_shapes) 
            delete shape;
    }
}

void DeleteShapeCommand::execute() {
    if (!_executed) {
        for (_storage->first(); !_storage->eol();) {
            PaintObject* obj = _storage->getCurrentObject();

            // Если объект есть в списке на удаление, извлекаем его
            if (std::find(
                _deleted_shapes.begin(), _deleted_shapes.end(), obj) != _deleted_shapes.end()) 
                _storage->extractCurrentObject(); 
            else 
                _storage->next();
        }
        _executed = true;
    }
}

void DeleteShapeCommand::undo() {
    if (_executed) {
        // Восстановление объектов с конца по своим индексам
        std::sort(_deleted_indices.begin(), _deleted_indices.end());

        for (int i = 0; i < _deleted_indices.size(); i++) 
            _storage->add(_deleted_shapes[i]);
      
        _executed = false;
    }
}

QString DeleteShapeCommand::getDescription() const {
    return "Delete " + QString::number(_deleted_shapes.size()) + " objects";
}

// MoveCommand

MoveCommand::MoveCommand(const std::vector<PaintObject*>& objects, const int dx, const int dy)
    : _moved_objects(objects), _dx(dx), _dy(dy), _executed(false) {}

void MoveCommand::execute() {
    if (!_executed) {
        for (auto obj : _moved_objects) {
            obj->move(_dx, _dy);
        }
        _executed = true;
    }
}

void MoveCommand::undo() {
    if (_executed) {
        for (auto obj : _moved_objects) {
            obj->move(-_dx, -_dy);
        }
        _executed = false;
    }
}

QString MoveCommand::getDescription() const {
    return "Move " + QString::number(_moved_objects.size()) + " objects";
}

// GroupCommand

GroupCommand::GroupCommand(
    MyStorage<PaintObject>* storage, 
    Group* group, 
    const std::vector<PaintObject*>& objects) 
    : _storage(storage), 
    _group(group), 
    _grouped_objects(objects), 
    _executed(false) {}

GroupCommand::~GroupCommand() {
    if (!_executed) 
        delete _group;
}

void GroupCommand::execute() {
    if (!_executed) {
        
        for (auto obj : _grouped_objects) {

            // Извлечени объектов из контейнера для добавления в группу
            for (_storage->first(); !_storage->eol();) {
                if (_storage->getCurrentObject() == obj) {
                    _storage->extractCurrentObject();
                    break;
                }
                else {
                    _storage->next();
                }
            }
            _group->addObject(obj);
        }
        _storage->add(_group);
        _executed = true;
    }
}

void GroupCommand::undo() {
    if (_executed) {
        for (_storage->first(); !_storage->eol();) {
            if (_storage->getCurrentObject() == _group) {
                _storage->extractCurrentObject();
                break;
            }
            else {
                _storage->next();
            }
        }

        // Возврат объектов из группы в контейнер
        for (auto obj : _grouped_objects) {
            _storage->add(obj);
        }

        _group->clear();
        _executed = false;
    }
}

QString GroupCommand::getDescription() const {
    return "Group " + QString::number(_grouped_objects.size()) + " objects";
}

// UngroupCommand

UngroupCommand::UngroupCommand(MyStorage<PaintObject>* storage, Group* group)
    : _storage(storage), _group(group), _executed(false) {

    // Сохранение всех жочерних объектов группы
    for (group->firstChild(); !group->eol(); group->nextChild()) {
        _child_objects.push_back(group->getCurrentChild());
    }
}

void UngroupCommand::execute() {
    if (!_executed) {
        // Изъятие группы из контейнера
        for (_storage->first(); !_storage->eol();) {
            if (_storage->getCurrentObject() == _group) {
                _storage->extractCurrentObject();
                break;
            }
            else {
                _storage->next();
            }
        }

        // Добавление дочерних объектов в контейнер
        for (auto obj : _child_objects) {
            obj->setSelected(true);
            _storage->add(obj);
        }

        _group->clear();
        _executed = true;
    }
}

void UngroupCommand::undo() {
    if (_executed) {
        // Изъятие дочерних объектов из контейнера
        for (auto obj : _child_objects) {
            for (_storage->first(); !_storage->eol();) {
                if (_storage->getCurrentObject() == obj) {
                    _storage->extractCurrentObject();
                    break;
                }
                else {
                    _storage->next();
                }
            }
            _group->addObject(obj);
        }

        // Добавление группы в контейнер
        _storage->add(_group);
        _group->setSelected(true);

        _executed = false;
    }
}

QString UngroupCommand::getDescription() const {
    return "Ungroup group with " + QString::number(_child_objects.size()) + " objects";
}

// ResizeCommand

ResizeCommand::ResizeCommand(
    const std::vector<PaintObject*>& objects, 
    const int scale)
    : _resized_objects(objects), 
    _scale(scale), 
    _executed(false) {}

void ResizeCommand::execute() {
    if (!_executed) {
        for (auto obj : _resized_objects) {
            obj->resize(_scale);
        }
        _executed = true;
    }
}

void ResizeCommand::undo() {
    if (_executed) {
        for (auto obj : _resized_objects) {
            obj->resize(-_scale);
        }
        _executed = false;
    }
}

QString ResizeCommand::getDescription() const {
    return "Resize " + QString::number(_resized_objects.size()) + " objects";
}

ColorChangeCommand::ColorChangeCommand(
    const std::vector<PaintObject*>& objects, const QColor& new_color) 
    : _colored_objects(objects), _new_color(new_color), _executed(false) {
    // Сохранение страых цветов фигур
    for (auto obj : objects) {
        Shape* shape = dynamic_cast<Shape*>(obj);
        if (shape) {
            _old_colors.push_back(shape->getColor());
        }
        else {
            _old_colors.push_back(Qt::blue);  // для групп
        }
    }
}

void ColorChangeCommand::execute() {
    if (!_executed) {
        for (auto obj : _colored_objects) {
            obj->setColor(_new_color);
        }
        _executed = true;
    }
}

void ColorChangeCommand::undo() {
    if (_executed) {
        for (size_t i = 0; i < _colored_objects.size(); ++i) {
            _colored_objects[i]->setColor(_old_colors[i]);
        }
        _executed = false;
    }
}

QString ColorChangeCommand::getDescription() const {
    return "Change color of " + QString::number(_colored_objects.size()) + " objects";
}

// AddArrowCommand

AddArrowCommand::AddArrowCommand(
    MyStorage<PaintObject>* storage, 
    PaintObject* source, 
    PaintObject* target) 
    : _storage(storage), 
    _source_object(source), 
    _target_object(target), 
    _arrow(nullptr), 
    _executed(false) {}


void AddArrowCommand::execute() {
    if (!_executed) {
        _arrow = new Arrow(_source_object, _target_object);
        _arrow->setSelected(true);
        _storage->add(_arrow);
        _executed = true;
    }
}

void AddArrowCommand::undo() {
    if (_executed) {
        // Удаление добавленной стрелки
        for (_storage->first(); !_storage->eol(); _storage->next()) {
            if (_storage->getCurrentObject() == _arrow) {
                _source_object->deleteObserver(_arrow);
                _target_object->deleteObserver(_arrow);
                _storage->deleteCurrentObject();
                break;
            }
        }
        _executed = false;
    }
}

QString AddArrowCommand::getDescription() const {
    return "Add arrow (" + _source_object->getType() + " -> " + _target_object->getType() + ")";
}

DeleteArrowCommand::DeleteArrowCommand(
    MyStorage<PaintObject>* storage, 
    Arrow* arrow) 
    : 
    _storage(storage), 
    _delete_arrow(arrow), 
    _source_object(nullptr), 
    _target_object(nullptr),
    _executed(false) {}

void DeleteArrowCommand::execute() {
    if (!_executed) {
        for (_storage->first(); !_storage->eol();) {
            Arrow* arrow = dynamic_cast<Arrow*>(_storage->getCurrentObject());

            // Удаление стрелки и связей с ней
            if (arrow == _delete_arrow) {
                _source_object = arrow->getSource();
                _target_object = arrow->getTarget();
                _source_object->deleteObserver(arrow);
                _target_object->deleteObserver(arrow);
                _storage->deleteCurrentObject();
                break;
            }
            else {
                _storage->next();
            }
        }
        _executed = true;
    }
}

void DeleteArrowCommand::undo() {
    if (_executed) {
        // Добавление стрелки и связи с объектами
        _delete_arrow = new Arrow(_source_object, _target_object);
        _delete_arrow->setSelected(true);
        _storage->add(_delete_arrow);
        _executed = false;
    }
}

QString DeleteArrowCommand::getDescription() const {
    return "Delete arrow (" + _source_object->getType() + " -> " + _target_object->getType() + ")";
}
