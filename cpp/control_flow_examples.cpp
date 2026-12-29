#include <iostream>
#include <vector>

auto pending_feature() -> void {
    ;  // Пустой оператор выполняет роль pass из Python.
}

auto main() -> int {
    const std::vector<int> numbers{1, 3, 5, 8, 9, 10};
    for (const int number : numbers) {
        if (number % 2 != 0) {
            continue;
        }
        std::cout << "Первое чётное число: " << number << '\n';
        break;
    }
    pending_feature();
    std::cout << "Пустой оператор C++ оставил тело заготовки без действий.\n";
    return 0;
}
