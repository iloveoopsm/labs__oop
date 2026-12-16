#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <clocale>

template <typename T, typename... Args>
T* create_item(Args&&... args);

class part {
protected:
    std::string name_;
    double weight_;

        part(const std::string& name, double weight)
        : name_(name), weight_(weight) {
    }

        template <typename T, typename... Args>
    friend T* create_item(Args&&... args);

public:
    virtual ~part() = default; 
    virtual void show_info() const {
        std::cout << "[Деталь] Название: " << name_ << ", Вес: " << weight_ << " кг\n";
    }
};

class assembly : public part {
protected:
    int part_count_;

        assembly(const std::string& name, double weight, int part_count)
        : part(name, weight), part_count_(part_count) {
    }

    template <typename T, typename... Args>
    friend T* create_item(Args&&... args);

public:
    void show_info() const override {
        std::cout << "[Сборка] Название: " << name_ << ", Вес: " << weight_
            << " кг, Количество деталей в узле: " << part_count_ << " шт.\n";
    }
};

template <typename T, typename... Args>
T* create_item(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

int main0() {
    setlocale(LC_ALL, "Russian");

        std::vector<part*> storage;

        storage.push_back(create_item<part>("Болт M8", 0.05));
    storage.push_back(create_item<assembly>("Редуктор в сборе", 12.4, 18));
    storage.push_back(create_item<part>("Шайба гроверная", 0.01));
    storage.push_back(create_item<assembly>("Корпус электродвигателя", 45.0, 6));

    std::cout << "--- Список элементов в хранилище (Задание 1) ---\n";
    for (const auto* item : storage) {
        item->show_info();     }

        for (auto* item : storage) {
        delete item;
    }
    storage.clear();

    std::cout << "\nВсе ресурсы успешно освобождены.\n";
    return 0;
}