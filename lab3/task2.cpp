#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <clocale>

class Base {
protected:
    int id_;

public:
    Base(int id) : id_(id) {}
    virtual ~Base() = default;

        virtual Base* clone() const {
        return new Base(*this);
    }

    virtual void show_behavior() const {
        std::cout << "Объект ID " << id_ << " -> Поведение базового класса [Base]\n";
    }
};

class Derived : public Base {
public:
    Derived(int id) : Base(id) {}

    Base* clone() const override {
        return new Derived(*this);
    }

    void show_behavior() const override {
        std::cout << "Объект ID " << id_ << " -> СПЕЦИФИЧНОЕ поведение потомка [Derived]\n";
    }
};

void add(std::vector<Base*>& storage, const Base& obj) {
    storage.push_back(obj.clone());
}

int main() {
    setlocale(LC_ALL, "Russian");
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::vector<Base*> storage;
    const int count = 6;

    std::cout << "1. Генерация объектов и передача их копий в хранилище:\n";
    for (int i = 0; i < count; ++i) {
        int r = std::rand();

        if (r % 2 == 0) {
            Base original_base(i + 1);
            std::cout << "Сгенерировано четное число (" << r << ") -> создан Base. Отправка копии в add().\n";
            add(storage, original_base);
        }
        else {
            Derived original_derived(i + 1);
            std::cout << "Сгенерировано нечетное число (" << r << ") -> создан Derived. Отправка копии в add().\n";
            add(storage, original_derived);
        }
                    }

    std::cout << "\n2. Извлечение объектов из хранилища и проверка их поведения:\n";
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << "Элемент [" << i << "]: ";
        storage[i]->show_behavior();     }

        for (auto* obj : storage) {
        delete obj;
    }
    storage.clear();

    std::cout << "\nВсе ресурсы хранилища успешно освобождены.\n";
    return 0;
}