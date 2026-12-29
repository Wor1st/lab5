"""Задания лабораторной работы № 5 по циклам."""

from __future__ import annotations

import argparse
import math
from collections.abc import Callable


def read_int(prompt: str, minimum: int, maximum: int | None = None) -> int:
    """Повторяет ввод, пока число не попадёт в заданный диапазон."""
    while True:
        try:
            value = int(input(prompt))
        except ValueError:
            print("Ошибка: введите целое число.")
            continue
        if value < minimum or (maximum is not None and value > maximum):
            upper = f" и не больше {maximum}" if maximum is not None else ""
            print(f"Ошибка: число должно быть не меньше {minimum}{upper}.")
            continue
        return value


def task1() -> None:
    """Печатает таблицу значений sin(x) от 0 до π с шагом π/10."""
    print("       x      sin(x)")
    print("--------------------")
    for index in range(11):
        x = math.pi * index / 10
        print(f"{x:8.4f} {math.sin(x):10.4f}")


def task2() -> None:
    """Вычисляет сумму, факториал и сумму квадратов чисел от 1 до N."""
    n = read_int("Введите N (0–20): ", 0, 20)
    total = 0
    factorial = 1
    squares = 0
    number = 1
    while number <= n:
        total += number
        factorial *= number
        squares += number * number
        number += 1
    print(f"Сумма чисел от 1 до {n}: {total}")
    print(f"Произведение чисел от 1 до {n} ({n}!): {factorial}")
    print(f"Сумма квадратов от 1 до {n}: {squares}")


def task3() -> None:
    """Выводит первые N чисел Фибоначчи итеративно."""
    count = read_int("Сколько чисел Фибоначчи вывести (0–93): ", 0, 93)
    first, second = 0, 1
    sequence: list[int] = []
    for _ in range(count):
        sequence.append(first)
        first, second = second, first + second
    print("Первые числа Фибоначчи:", " ".join(map(str, sequence)))


def task4() -> None:
    """Раскладывает положительное целое число на простые множители."""
    original = read_int("Введите положительное целое число: ", 1)
    remainder = original
    divisor = 2
    factors: list[int] = []
    while remainder > 1:
        if divisor > remainder // divisor:
            break
        while remainder % divisor == 0:
            factors.append(divisor)
            remainder //= divisor
        divisor += 1
    if remainder > 1:
        factors.append(remainder)
    if factors:
        print(f"{original} = {' × '.join(map(str, factors))}")
    else:
        print(f"{original} не имеет простых множителей.")


def task5() -> None:
    """Считает параметры цифр и выводит число в обратном порядке."""
    number = read_int("Введите неотрицательное целое число: ", 0)
    remainder = number
    count = 0
    digit_sum = 0
    digit_product = 1
    reversed_number = 0
    if remainder == 0:
        count = 1
        digit_product = 0
    while remainder > 0:
        digit = remainder % 10
        count += 1
        digit_sum += digit
        digit_product *= digit
        reversed_number = reversed_number * 10 + digit
        remainder //= 10
    print(f"Количество цифр: {count}")
    print(f"Сумма цифр: {digit_sum}")
    print(f"Произведение цифр: {digit_product}")
    print(f"Число в обратном порядке: {reversed_number}")


def task6() -> None:
    """Проверяет целое число на цифровой палиндром."""
    number = read_int("Введите целое число: ", -(2**31), 2**31 - 1)
    if number < 0:
        print(f"{number} — не палиндром.")
        return
    original = number
    remainder = number
    reversed_number = 0
    while remainder > 0:
        reversed_number = reversed_number * 10 + remainder % 10
        remainder //= 10
    result = "палиндром" if original == reversed_number else "не палиндром"
    print(f"{original} — {result}.")


def print_rectangle(height: int, width: int) -> None:
    for _ in range(height):
        print("*" * width)


def print_right_triangle(height: int) -> None:
    for row in range(1, height + 1):
        print("*" * row)


def print_tree(height: int) -> None:
    for row in range(1, height + 1):
        print(" " * (height - row) + "*" * (2 * row - 1))


def print_diamond(height: int) -> None:
    widest = 2 * ((height + 1) // 2) - 1
    for row in range(height):
        stars = 2 * min(row + 1, height - row) - 1
        print(" " * ((widest - stars) // 2) + "*" * stars)


def task7() -> None:
    """Печатает одну из четырёх фигур вложенными циклами."""
    print("1 — прямоугольник; 2 — прямоугольный треугольник")
    print("3 — ёлочка; 4 — ромб")
    shape = read_int("Выберите фигуру (1–4): ", 1, 4)
    height = read_int("Введите высоту (1–40): ", 1, 40)
    if shape == 1:
        width = read_int("Введите ширину (1–40): ", 1, 40)
        print_rectangle(height, width)
    elif shape == 2:
        print_right_triangle(height)
    elif shape == 3:
        print_tree(height)
    else:
        print_diamond(height)


def task8() -> None:
    """Проверяет групповой вариант 2: является ли число совершенным."""
    number = read_int("Введите положительное число (1–1000000000000): ", 1, 10**12)
    divisor_sum = 0 if number == 1 else 1
    for divisor in range(2, math.isqrt(number) + 1):
        if number % divisor != 0:
            continue
        divisor_sum += divisor
        paired_divisor = number // divisor
        if paired_divisor != divisor:
            divisor_sum += paired_divisor
    if divisor_sum == number:
        print(f"{number} — совершенное число; сумма собственных делителей равна {divisor_sum}.")
    else:
        print(f"{number} — не совершенное число; сумма собственных делителей равна {divisor_sum}.")


TASKS: dict[int, Callable[[], None]] = {
    1: task1,
    2: task2,
    3: task3,
    4: task4,
    5: task5,
    6: task6,
    7: task7,
    8: task8,
}


def main() -> None:
    parser = argparse.ArgumentParser(description="Задания лабораторной работы № 5")
    parser.add_argument("task", nargs="?", type=int, choices=TASKS)
    args = parser.parse_args()
    task = args.task
    if task is None:
        print("Задания 1–7: циклы и обработка чисел; 8: групповой вариант 2")
        task = read_int("Введите номер задания (1–8): ", 1, 8)
    TASKS[task]()


if __name__ == "__main__":
    main()
