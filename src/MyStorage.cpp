#include "MyStorage.h"

template <class T>
void MyStorage<T>::saveToFile(const QString& filename) {
	QFile file(filename);

	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;

	QTextStream out(&file);

	out << _items.size() << "\n";

	for (auto obj : _items) {
		obj->save(out);
	}

	file.close();
}

template <class T>
void MyStorage<T>::loadFromFile(const QString& filename, PaintObjectFactory& factory) {
	QFile file(filename);

	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		return;

	QTextStream in(&file);

	int count;
	in >> count;

	for (int i = 0; i < count; i++) {
		QString type;
		in >> type;

		PaintObject* obj = factory.createObject(type);

		if (obj) {
			obj->load(in, factory);
			_items.push_back(static_cast<T*>(obj));
		}
	}

	file.close();

	update();
}

template class MyStorage<PaintObject>;
