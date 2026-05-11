#pragma once

#include <vector>

/* Интерфейс наблюдателя */
class Observer {
public:
    virtual ~Observer() {}
    virtual void onUpdate() = 0;
};

/* Абстрактный класс наблюдаемого объекта */
class ObservableObject {
private:
    std::vector<Observer*> _observers;

public:
    // Добавление наблюдателя
    void addObserver(Observer* observer) {
        _observers.push_back(observer);
    }

    // Удаление наблюдателя
    void deleteObserver(Observer* observer) {
        auto it = std::find(_observers.begin(), _observers.end(), observer);
        if (it != _observers.end()) {
            _observers.erase(it);
        }
    }

    // Удаление всех наблюдателей
    void clearObservers() {
        _observers.clear(); 
    }

    virtual ~ObservableObject() {}

protected:
    // Оповещение наблюдателей об обновлении 
    void notifyObservers() {
        for (const auto& observer : _observers) {
            observer->onUpdate();
        }
    }
};
