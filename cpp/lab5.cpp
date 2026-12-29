#include <cmath>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

auto read_integer(const std::string& prompt, long long minimum,
                  long long maximum = std::numeric_limits<long long>::max()) -> long long {
    long long value{};
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cout << "Ошибка: введите целое число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (value < minimum || value > maximum) {
            std::cout << "Ошибка: число вне допустимого диапазона.\n";
            continue;
        }
        return value;
    }
}

auto task1() -> void {
    std::cout << "       x      sin(x)\n";
    std::cout << "--------------------\n";
    for (int index = 0; index <= 10; ++index) {
        const double x = std::acos(-1.0) * index / 10.0;
        std::cout << std::fixed << std::setprecision(4) << std::setw(8) << x << ' '
                  << std::setw(10) << std::sin(x) << '\n';
    }
}

auto task2() -> void {
    const long long n = read_integer("Введите N (0–20): ", 0, 20);
    long long total{};
    long long factorial{1};
    long long squares{};
    long long number{1};
    while (number <= n) {
        total += number;
        factorial *= number;
        squares += number * number;
        ++number;
    }
    std::cout << "Сумма чисел от 1 до " << n << ": " << total << '\n';
    std::cout << "Произведение чисел от 1 до " << n << " (" << n << "!): " << factorial << '\n';
    std::cout << "Сумма квадратов от 1 до " << n << ": " << squares << '\n';
}

auto task3() -> void {
    const long long count = read_integer("Сколько чисел Фибоначчи вывести (0–93): ", 0, 93);
    long long first{};
    long long second{1};
    std::cout << "Первые числа Фибоначчи:";
    for (long long index = 0; index < count; ++index) {
        std::cout << ' ' << first;
        const long long next_first = second;
        if (index + 2 < count) {
            second = first + second;
        }
        if (index + 1 < count) {
            first = next_first;
        }
    }
    std::cout << '\n';
}

auto task4() -> void {
    const long long original = read_integer("Введите положительное целое число: ", 1);
    long long remainder = original;
    long long divisor{2};
    std::vector<long long> factors;
    while (remainder > 1) {
        if (divisor > remainder / divisor) {
            break;
        }
        while (remainder % divisor == 0) {
            factors.push_back(divisor);
            remainder /= divisor;
        }
        ++divisor;
    }
    if (remainder > 1) {
        factors.push_back(remainder);
    }
    if (factors.empty()) {
        std::cout << original << " не имеет простых множителей.\n";
        return;
    }
    std::cout << original << " = ";
    for (std::size_t index = 0; index < factors.size(); ++index) {
        if (index > 0) {
            std::cout << " × ";
        }
        std::cout << factors[index];
    }
    std::cout << '\n';
}

auto task5() -> void {
    const unsigned long long number = static_cast<unsigned long long>(
        read_integer("Введите неотрицательное целое число: ", 0));
    unsigned long long remainder = number;
    unsigned long long reversed{};
    unsigned long long digit_product{1};
    int count{};
    unsigned long long digit_sum{};
    if (remainder == 0) {
        count = 1;
        digit_product = 0;
    }
    while (remainder > 0) {
        const unsigned long long digit = remainder % 10;
        ++count;
        digit_sum += digit;
        digit_product *= digit;
        reversed = reversed * 10 + digit;
        remainder /= 10;
    }
    std::cout << "Количество цифр: " << count << '\n';
    std::cout << "Сумма цифр: " << digit_sum << '\n';
    std::cout << "Произведение цифр: " << digit_product << '\n';
    std::cout << "Число в обратном порядке: " << reversed << '\n';
}

auto task6() -> void {
    const long long number = read_integer("Введите целое число: ", -2147483647LL - 1, 2147483647);
    if (number < 0) {
        std::cout << number << " — не палиндром.\n";
        return;
    }
    const long long original = number;
    long long remainder = number;
    long long reversed{};
    while (remainder > 0) {
        reversed = reversed * 10 + remainder % 10;
        remainder /= 10;
    }
    std::cout << original << " — "
              << (original == reversed ? "палиндром" : "не палиндром") << ".\n";
}

auto print_rectangle(int height, int width) -> void {
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}

auto print_right_triangle(int height) -> void {
    for (int row = 1; row <= height; ++row) {
        for (int column = 0; column < row; ++column) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}

auto print_tree(int height) -> void {
    for (int row = 1; row <= height; ++row) {
        for (int space = 0; space < height - row; ++space) {
            std::cout << ' ';
        }
        for (int star = 0; star < 2 * row - 1; ++star) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}

auto print_diamond(int height) -> void {
    const int widest = 2 * ((height + 1) / 2) - 1;
    for (int row = 0; row < height; ++row) {
        const int stars = 2 * ((row + 1 < height - row) ? row + 1 : height - row) - 1;
        for (int space = 0; space < (widest - stars) / 2; ++space) {
            std::cout << ' ';
        }
        for (int star = 0; star < stars; ++star) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}

auto task7() -> void {
    std::cout << "1 — прямоугольник; 2 — прямоугольный треугольник\n";
    std::cout << "3 — ёлочка; 4 — ромб\n";
    const int shape = static_cast<int>(read_integer("Выберите фигуру (1–4): ", 1, 4));
    const int height = static_cast<int>(read_integer("Введите высоту (1–40): ", 1, 40));
    if (shape == 1) {
        const int width = static_cast<int>(read_integer("Введите ширину (1–40): ", 1, 40));
        print_rectangle(height, width);
    } else if (shape == 2) {
        print_right_triangle(height);
    } else if (shape == 3) {
        print_tree(height);
    } else {
        print_diamond(height);
    }
}

auto task8() -> void {
    const long long number = read_integer("Введите положительное число (1–1000000000000): ", 1,
                                         1'000'000'000'000LL);
    long long divisor_sum = number == 1 ? 0 : 1;
    for (long long divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor != 0) {
            continue;
        }
        divisor_sum += divisor;
        const long long paired_divisor = number / divisor;
        if (paired_divisor != divisor) {
            divisor_sum += paired_divisor;
        }
    }
    if (divisor_sum == number) {
        std::cout << number << " — совершенное число; сумма собственных делителей равна "
                  << divisor_sum << ".\n";
    } else {
        std::cout << number << " — не совершенное число; сумма собственных делителей равна "
                  << divisor_sum << ".\n";
    }
}

auto run_task(int task) -> void {
    switch (task) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        case 3:
            task3();
            break;
        case 4:
            task4();
            break;
        case 5:
            task5();
            break;
        case 6:
            task6();
            break;
        case 7:
            task7();
            break;
        case 8:
            task8();
            break;
        default:
            std::cout << "Ошибка: номер задания должен быть от 1 до 8.\n";
    }
}

auto main(int argc, char* argv[]) -> int {
    int task{};
    if (argc > 1) {
        try {
            task = std::stoi(argv[1]);
        } catch (const std::exception&) {
            std::cerr << "Передайте номер задания от 1 до 8.\n";
            return 1;
        }
    } else {
        std::cout << "Задания 1–7: циклы и обработка чисел; 8: групповой вариант 2\n";
        task = static_cast<int>(read_integer("Введите номер задания (1–8): ", 1, 8));
    }
    run_task(task);
    return 0;
}
