# Определение концепта `ComplexConcept<T>`

### Требования:
- `T` должен иметь метод `hash()`, возвращаемый тип которого конвертируем в `long` (проверка через `std::convertible_to`).
- `T` должен иметь метод `toString()`, возвращаемый тип которого точно равен `std::string` (проверка через `std::same_as`).
- `T` не должен иметь виртуального деструктора (проверка через `std::has_virtual_destructor`).

### Сборка:
```bash
mkdir -p build
cd build
cmake ..
cmake --build .
./complex_concept_example
```