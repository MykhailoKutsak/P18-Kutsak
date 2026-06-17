#include <iostream>
#include <stdexcept> // Для обробки помилок (out_of_range)

template <typename T>
class Vector {
private:
    T* buffer;          // Вказівник на наш динамічний масив (буфер)
    size_t current_size; // Скільки елементів лежить у векторі зараз
    size_t capacity;     // Загальний розмір буфера

    // Приватна функція для розширення буфера, коли місця вже нема
    void resize() {
        // Якщо на старті 0, виділяємо 1 місце, інакше просто множимо на 2
        capacity = (capacity == 0) ? 1 : capacity * 2;

        T* new_buffer = new T[capacity]; // Виділяємо нову пам'ять

        // Копіюємо старі дані в новий буфер
        for (size_t i = 0; i < current_size; ++i) {
            new_buffer[i] = buffer[i];
        }

        delete[] buffer; // Видаляємо старий буфер, щоб пам'ять не текла
        buffer = new_buffer; // Перенаправляємо вказівник на новий масив
    }

public:
    // Конструктор (на початку все по нулях)
    Vector() : buffer(nullptr), current_size(0), capacity(0) {}

    // Чистимо пам'ять
    ~Vector() {
        delete[] buffer;
    }

    // 1. Додавання елемента в кінець вектора
    void push_back(const T& value) {
        if (current_size >= capacity) {
            resize(); // Якщо місця нема — розширюємося
        }
        buffer[current_size] = value;
        current_size++;
    }

    // 2. Додавання елемента за індексом
    void insert(size_t index, const T& value) {
        //якщо індекс більший за поточний розмір — це помилка
        if (index > current_size) {
            throw std::out_of_range("Error: Index is too big!");
        }

        if (current_size >= capacity) {
            resize(); // Перевіряємо, чи є місце
        }

        // Зсуваємо елементи вправо, щоб звільнити місце
        for (size_t i = current_size; i > index; --i) {
            buffer[i] = buffer[i - 1];
        }

        buffer[index] = value;
        current_size++;
    }

    // 3. Видалення елемента за індексом
    void erase(size_t index) {
        // Перевіряємо, чи є що видаляти і чи доступний індекс
        if (current_size == 0) {
            throw std::underflow_error("Error: Vector is empty!");
        }
        if (index >= current_size) {
            throw std::out_of_range("Error: Index is too big!");
        }

        // Зсуваємо елементи вліво, ховаючи старий елемент
        for (size_t i = index; i < current_size - 1; ++i) {
            buffer[i] = buffer[i + 1];
        }

        current_size--;
    }

    // 4. Отримання елемента за індексом
    T& get(size_t index) const {
        // Перевірка на вихід за межі
        if (index >= current_size) {
            throw std::out_of_range("Error: Index is too big!");
        }
        return buffer[index];
    }

    // 5. Отримання кількості елементів у векторі
    size_t getSize() const {
        return current_size;
    }

    // 6. Отримання місткості буфера
    size_t getCapacity() const {
        return capacity;
    }

    // Допоміжна ф-ія для виведення на екран
    void print() const {
        if (current_size == 0) {
            std::cout << "[Empty]";
        } else {
            std::cout << "[ ";
            for (size_t i = 0; i < current_size; ++i) {
                std::cout << buffer[i] << " ";
            }
            std::cout << "]";
        }
        std::cout << " (Size: " << current_size << ", Capacity: " << capacity << ")\n";
    }
};

// Тут мені довелося шукати костиль, тпу кажемо компілятору згенерувати код для типу int, щоб main.cpp його побачив, бо в мене з цим проблеми були
template class Vector<int>;
