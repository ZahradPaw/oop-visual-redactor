#include "ObjectTreeView.h"

ObjectTreeView::ObjectTreeView(MyStorage<PaintObject>* storage, QWidget* parent)
    : QTreeWidget(parent), _storage(storage) {

    setHeaderLabel("Объекты");
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setIndentation(10);
    
    connect(this, &QTreeWidget::itemSelectionChanged, 
        this, &ObjectTreeView::onItemSelectionChanged);

    // Подписка на контейнер с объектами
    if (_storage) _storage->addObserver(this);
    
    _rebuildTree();
}

ObjectTreeView::~ObjectTreeView() {}

void ObjectTreeView::onUpdate() {
    _rebuildTree(); 
    _updateSelection();
}

void ObjectTreeView::_rebuildTree() {
    blockSignals(true);

    clear();
    
    // Пустой список
    if (!_storage || _storage->getCount() == 0) {
        QTreeWidgetItem* emptyItem = new QTreeWidgetItem(this);
        emptyItem->setText(0, "Нет объектов");
        emptyItem->setFlags(emptyItem->flags() & ~Qt::ItemIsSelectable);
        blockSignals(false);
        return;
    }

    QTreeWidgetItem* root = new QTreeWidgetItem(this);
    root->setText(0, "Все объекты");
    root->setExpanded(true);
    
    // Добавление всех элементов в дерево
    for (_storage->first(); !_storage->eol(); _storage->next()) {
        _addObjectToTree(root, _storage->getCurrentObject());
    }

    blockSignals(false);
}

void ObjectTreeView::_addObjectToTree(QTreeWidgetItem* parent, PaintObject* obj) {
    if (!obj) return;

    QTreeWidgetItem* item = new QTreeWidgetItem(parent);
    QString name = obj->getType();

    // Информация о группе
    Group* group = dynamic_cast<Group*>(obj);
    if (group) 
        name += " (" + QString::number(group->getCount()) + " объекта)";

    // Информация о стрелке
    Arrow* arrow = dynamic_cast<Arrow*>(obj);
    if (arrow) {
        if (arrow->getSource() && arrow->getTarget())
            name += ": " + arrow->getSource()->getType() + " -> " + arrow->getTarget()->getType();
    }

    item->setText(0, name);
    item->setData(0, Qt::UserRole, QVariant::fromValue(obj));
    item->setExpanded(true); 

    // Если это группа, рекурсивное добавление его содержимого
    if (group) {
        for (group->firstChild(); !group->eol(); group->nextChild()) {
            _addObjectToTree(item, group->getCurrentChild());
        }
    }
}

void ObjectTreeView::_updateSelection() {
    if (!_storage || _storage->getCount() == 0) return;

    blockSignals(true);

    // Рекурсивная функция для обновления выделения
    std::function<void(QTreeWidgetItem*)> updateItem = [&](QTreeWidgetItem* item) {
        if (!item) return;

        PaintObject* obj = item->data(0, Qt::UserRole).value<PaintObject*>();
        if (obj) item->setSelected(obj->getSelected());
       
        for (int i = 0; i < item->childCount(); ++i) 
            updateItem(item->child(i));
    };

    // Обновление всех выделенных элементов с верхнего уровня
    for (int i = 0; i < topLevelItemCount(); ++i) {
        updateItem(topLevelItem(i));
    }

    blockSignals(false);
}

void ObjectTreeView::onItemSelectionChanged() {
    if (!_storage || _storage->getCount() == 0) return;

    // Отмена выделения всех объектов
    for (_storage->first(); !_storage->eol(); _storage->next()) {
        _storage->getCurrentObject()->setSelected(false);
    }

    // Функция для рекурсивного поиска и выделения объектов контейнера
    std::function<void(QTreeWidgetItem*)> processItem = [&](QTreeWidgetItem* item) {
        if (!item) return;

        PaintObject* obj = item->data(0, Qt::UserRole).value<PaintObject*>();
        if (obj && item->isSelected()) {
            obj->setSelected(true);
        }

        for (int i = 0; i < item->childCount(); ++i) 
            processItem(item->child(i));
    };

    // Обновление всех выделенных элементов с верхнего уровня
    for (int i = 0; i < topLevelItemCount(); ++i) {
        processItem(topLevelItem(i));
    }

    // Обновление выделений для вложенных в группы объектов
    _updateSelection(); 

    emit objectSelected(nullptr);
}
