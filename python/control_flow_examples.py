"""Короткие примеры break, continue и pass."""


def pending_feature() -> None:
    """Заготовка функции: pass сохраняет синтаксически нужное тело."""
    pass


def main() -> None:
    numbers = [1, 3, 5, 8, 9, 10]
    for number in numbers:
        if number % 2 != 0:
            continue
        print(f"Первое чётное число: {number}")
        break

    pending_feature()
    print("pass оставил тело заготовки пустым.")


if __name__ == "__main__":
    main()
