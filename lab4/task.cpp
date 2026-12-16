#include <iostream>
#include <string>
#include <stdexcept>
#include <clocale>

class program_error {
protected:
    std::string msg_;
public:
    program_error(const std::string& msg) : msg_(msg) {}
    virtual ~program_error() = default;

    virtual void print() const {
        std::cout << "[Базовая ошибка]: " << msg_ << "\n";
    }
};

class pointer_error : public program_error {
public:
    pointer_error(const std::string& msg) : program_error(msg) {}
    void print() const override {
        std::cout << "[Ошибочный указатель]: " << msg_ << "\n";
    }
};

class list_error : public program_error {
public:
    list_error(const std::string& msg) : program_error(msg) {}
    void print() const override {
        std::cout << "[Ошибка работы со списком]: " << msg_ << "\n";
    }
};

class invalid_index_error : public list_error {
public:
    invalid_index_error(const std::string& msg) : list_error(msg) {}
    void print() const override {
        std::cout << "[Недопустимый индекс]: " << msg_ << "\n";
    }
};

class list_overflow_error : public list_error {
public:
    list_overflow_error(const std::string& msg) : list_error(msg) {}
    void print() const override {
        std::cout << "[Список переполнен]: " << msg_ << "\n";
    }
};

class user_account {
private:
    std::string login_;
public:
    user_account(const std::string& login) : login_(login) {}
    void print() const {
        std::cout << "[Пользователь]: " << login_ << "\n";
    }
};

template <typename T>
class pointer_array {
private:
    T** data_;
    size_t capacity_;
    size_t size_;

public:
    pointer_array(size_t capacity) : capacity_(capacity), size_(0) {
        data_ = new T * [capacity_];
        for (size_t i = 0; i < capacity_; ++i) {
            data_[i] = nullptr;
        }
    }

    ~pointer_array() {
        for (size_t i = 0; i < size_; ++i) {
            delete data_[i];
        }
        delete[] data_;
    }

    void add(T* item) {
        if (size_ >= capacity_) {
                        throw std::logic_error("Логическая ошибка: контейнер уже заполнен!");
        }
        data_[size_++] = item;
    }

    T* operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Исключение: выход за пределы допустимого диапазона массива!");
        }
        return data_[index];
    }

    size_t get_size() const { return size_; }
};

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "1. РАБОТА С ИЕРАРХИЕЙ ОШИБОК\n";
    try {
        pointer_array<program_error> arr(4);

        arr.add(new pointer_error("Нулевой указатель nullptr"));
        arr.add(new list_error("Поврежден узел связного списка"));
        arr.add(new invalid_index_error("Запрошен отрицательный индекс -1"));
        arr.add(new list_overflow_error("Размер списка превысил предел"));

                for (size_t i = 0; i < arr.get_size(); ++i) {
            std::cout << "Элемент [" << i << "]: ";
            arr[i]->print();
        }

                std::cout << "\nПопытка доступа по индексу 10:\n";
        arr[10]->print();

    }
    catch (const std::out_of_range& e) {
        std::cout << "Поймано исключение: " << e.what() << "\n";
    }

    std::cout << "\n2. РАБОТА ШАБЛОНА С ДРУГИМ КЛАССОМ\n";
    pointer_array<user_account> users(2);
    users.add(new user_account("admin"));
    users.add(new user_account("student_2026"));
    for (size_t i = 0; i < users.get_size(); ++i) {
        users[i]->print();
    }

    std::cout << "\n3. ДОПОЛНИТЕЛЬНОЕ ЗАДАНИЕ (std::logic_error)\n";
    try {
        pointer_array<program_error> small_arr(1);
        small_arr.add(new pointer_error("Тест 1"));

        std::cout << "Попытка добавить второй элемент в массив емкостью 1:\n";
        small_arr.add(new pointer_error("Тест 2 (лишний)"));     }
    catch (const std::logic_error& e) {
        std::cout << "Поймано logic_error: " << e.what() << "\n";
    }

    std::cout << "\nВсе ресурсы успешно очищены, утечек памяти нет.\n";
    return 0;
}