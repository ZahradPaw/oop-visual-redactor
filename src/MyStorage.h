#pragma once

#include "stdafx.h"
#include "PaintObject.h"
#include "Observer.h"

/* Класс контейнера */
template <typename T>
class MyStorage : public ObservableObject {
private:
	std::vector<T*> _items;  // приватный контейнер
	std::vector<T*>::iterator _itr;  // итератор контейнера
	std::vector<T*>::reverse_iterator _ritr;  // обратный итератор

public:
	MyStorage() {}

	~MyStorage() {
		clearObservers(); 
		clear();
	}

	// Добавление нового объекта
	void add(T* object) {
		_items.push_back(object);
		notifyObservers();
	}

	int getCount() const { 
		return _items.size(); 
	}

	// Итераторы
	void first() { _itr = _items.begin(); }
	void rfirst() { _ritr = _items.rbegin(); }
	void next() { if (!eol()) ++_itr; }
	void rnext() { if (!reol()) ++_ritr; }
	bool eol() const { return _itr == _items.end(); }
	bool reol() const { return _ritr == _items.rend(); }

	// Получение текущего объекта
	T* getCurrentObject() const {
		return *_itr; 
	}

	// Получение текущего объекта справа
	T* getCurrentRightObject() const {
		return *_ritr;
	}

	// Получение последнего элемента
	T* getLastObject() const {
		return _items.back();
	}

	// Удаление текущего объекта
	void deleteCurrentObject() {
		delete *_itr;
		_itr = _items.erase(_itr);
	}

	// Изъятие текущего объекта и возвращение его
	T* extractCurrentObject() {
		T* result = *_itr;
		_itr = _items.erase(_itr);
		return result; 
	}

	// Очистка контейнера
	void clear() {
		_items.clear();
		update();
	}

	// Обновление списка 
	void update() {
		first();
		rfirst();
		notifyObservers(); 
	}

	// Сохранение и загрузка объектов в файл
	void saveToFile(const QString& filename);
	void loadFromFile(const QString& filename, PaintObjectFactory& factory);
};
