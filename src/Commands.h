#pragma once

#include "stdafx.h"
#include "PaintObject.h"
#include "MyStorage.h"
#include "Shape.h"
#include "Group.h"
#include "Arrow.h"

/* Интерфейс команды */
class Command {
public:
    virtual ~Command() {}
    virtual void execute() = 0;  // выполение 
    virtual void undo() = 0;  // отменить действие 
    virtual QString getDescription() const = 0;  // получение описания
};

/* Менеджер комманд */
class CommandManager {
private:
    std::vector<Command*> _history;  // история действий
    std::vector<Command*> _redo_history;  // стек отмененых действий
    static const int MAX_HISTORY_SIZE = 100;  // максимальная длина истории

public:
    ~CommandManager();

    void execute(Command* cmd);  // выполнение команды
    void undo();  // отмена последней команды
    void redo();  // повторить отмененую команду
    void clear();  // очистка команд

    bool canUndo() const { return !_history.empty(); }
    bool canRedo() const { return !_redo_history.empty(); }

    // Получение описания команд
    QString getUndoDescription() const;  
    QString getRedoDescription() const;
};

/* Команда добавление объекта */
class AddShapeCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // контейнер с объектами 
    PaintObject* _shape;  // новый добавленный объект
    bool _executed;  

public:
    AddShapeCommand(MyStorage<PaintObject>* storage, PaintObject* shape);
    ~AddShapeCommand();

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда удаления объекта */
class DeleteShapeCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // контейнер с объектами
    std::vector<PaintObject*> _deleted_shapes;  // объекты для удаления
    std::vector<int> _deleted_indices;  // индексы удаляемых объектов
    bool _executed;

public:
    DeleteShapeCommand(MyStorage<PaintObject>* storage, const std::vector<PaintObject*>& shapes);
    ~DeleteShapeCommand();
    
    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда перемещения */
class MoveCommand : public Command {
private:
    std::vector<PaintObject*> _moved_objects;  // передвигаемые объекты
    int _dx, _dy;  // перемещение
    bool _executed;

public:
    MoveCommand(const std::vector<PaintObject*>& objects, const int dx, const int dy);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда группировки */
class GroupCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // объекты
    Group* _group;  // новая группа
    std::vector<PaintObject*> _grouped_objects;  // объекты для группировки
    bool _executed;

public:
    GroupCommand(
        MyStorage<PaintObject>* storage, 
        Group* group, 
        const std::vector<PaintObject*>& objects);
    ~GroupCommand();

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда разгруппировки */
class UngroupCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // объекты
    Group* _group;  // группа для разгруппировки
    std::vector<PaintObject*> _child_objects;  // объекты в группе
    bool _executed;

public:
    UngroupCommand(MyStorage<PaintObject>* storage, Group* group);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда изменений размеров объектов */
class ResizeCommand : public Command {
private:
    std::vector<PaintObject*> _resized_objects;  // объекты для изменений размеров
    int _scale;  // значение увеличения размера
    bool _executed;

public:
    ResizeCommand(const std::vector<PaintObject*>& objects, const int scale);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда изменения цвета */
class ColorChangeCommand : public Command {
private:
    std::vector<PaintObject*> _colored_objects;  // объекты для изменения цвета
    std::vector<QColor> _old_colors;  // старые цвета объектов
    QColor _new_color;  // новый цвет
    bool _executed;

public:
    ColorChangeCommand(const std::vector<PaintObject*>& objects, const QColor& new_color);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда добавления стрелки между объектами */
class AddArrowCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // контейнер с объектами 
    PaintObject* _source_object;  // исходный объект (от него идет стрелка)
    PaintObject* _target_object;  // целевой объект (к нему идет стрелка)
    Arrow* _arrow;  // новая стрелка
    bool _executed;

public:
    AddArrowCommand(MyStorage<PaintObject>* storage, PaintObject* source, PaintObject* target);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};

/* Команда удаления стрелки между объектами */
class DeleteArrowCommand : public Command {
private:
    MyStorage<PaintObject>* _storage;  // контейнер с объектами 
    PaintObject* _source_object;  // исходный объект (от него идет стрелка)
    PaintObject* _target_object;  // целевой объект (к нему идет стрелка)
    Arrow* _delete_arrow;  // удаляемая стрелка
    bool _executed;

public:
    DeleteArrowCommand(MyStorage<PaintObject>* storage, Arrow* arrow);

    // Методы Command
    void execute() override;
    void undo() override;
    QString getDescription() const override;
};
