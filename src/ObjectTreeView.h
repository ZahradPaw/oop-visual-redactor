#pragma once

#include "stdafx.h"
#include "Observer.h"
#include "MyStorage.h"
#include "PaintObject.h"
#include "Group.h"
#include "Arrow.h"

/* Класс дерева объектов */
class ObjectTreeView : public QTreeWidget, public Observer {
    Q_OBJECT

private:
    MyStorage<PaintObject>* _storage;  // контейнер с объектами

    void _rebuildTree();  // обновление дерева 
    void _addObjectToTree(QTreeWidgetItem* parent, PaintObject* obj);  // добавление объекта
    void _updateSelection();  // обновление выбранных объектов дерева

private slots:
    void onItemSelectionChanged();  // изменение выбранности элементов в дереве

public:
    explicit ObjectTreeView(MyStorage<PaintObject>* storage, QWidget* parent = nullptr);
    ~ObjectTreeView();

    // Реализация Observer
    void onUpdate() override; 

signals:
    void objectSelected(PaintObject* obj);  // сигнал выбора объекта

};
