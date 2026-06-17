#include <iostream>

// Попереднє оголошення класу
// Просто показуємо клас, аби компілятор знав, що таке існує у Vector.cpp
template <typename T>
class Vector {
private:
    T* buffer;
    size_t current_size;
    size_t capacity;
    void resize();
public:
    Vector();
    ~Vector();
    void push_back(const T& value);
    void insert(size_t index, const T& value);
    void erase(size_t index);
    T& get(size_t index) const;
    size_t getSize() const;
    size_t getCapacity() const;
    void print() const;
};

// Саме меню
int main() {
    Vector<int> vec; // Створюємо об'єкт класу, код якого лежить у Vector.cpp
    int choice;

    do {
        std::cout << "\nMenu\n";
        std::cout << "1. Add element to end\n";
        std::cout << "2. Add element by index\n";
        std::cout << "3. Delete element by index\n";
        std::cout << "4. Get element by index\n";
        std::cout << "5. Show size and capacity\n";
        std::cout << "6. Print all vector\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice option: ";
        std::cin >> choice;

        try {
            if (choice == 1) {
                int val;
                std::cout << "Enter number: ";
                std::cin >> val;
                vec.push_back(val);
                std::cout << "Success\n";
            }
            else if (choice == 2) {
                size_t idx;
                int val;
                std::cout << "Enter index: ";
                std::cin >> idx;
                std::cout << "Enter number: ";
                std::cin >> val;
                vec.insert(idx, val);
                std::cout << "Success\n";
            }
            else if (choice == 3) {
                size_t idx;
                std::cout << "Enter index to delete: ";
                std::cin >> idx;
                vec.erase(idx);
                std::cout << "Success\n";
            }
            else if (choice == 4) {
                size_t idx;
                std::cout << "Enter index: ";
                std::cin >> idx;
                std::cout << "Value is: " << vec.get(idx) << "\n";
            }
            else if (choice == 5) {
                std::cout << "Size: " << vec.getSize() << "\n";
                std::cout << "Capacity: " << vec.getCapacity() << "\n";
            }
            else if (choice == 6) {
                std::cout << "Vector now: ";
                vec.print();
            }
            else if (choice != 0) {
                std::cout << "Vrong choice, yry again\n";
            }
        }
        // Перевіряємо напомилки, якщо користувач ввів щось не таке
        catch (const std::exception& e) {
            std::cerr << "\nError " << e.what() << "\n";
        }

    } while (choice != 0);

    std::cout << "End\n";
    return 0;
}
