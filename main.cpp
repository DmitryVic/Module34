#include <concepts>      // std::convertible_to, std::same_as
#include <string>        // std::string
#include <type_traits>   // std::has_virtual_destructor_v
#include <utility>       // std::declval
#include <iostream>

// Концепт ComplexConcept:
// Используем requires-выражение для проверки наличия методов и их возвращаемых типов
// Для проверки отсутствия виртуального деструктора используем std::has_virtual_destructor_v
template<typename T>
concept ComplexConcept =
    requires(const T& t) {                                  // проверяем методы на const-ссылке (поддерживает const-методы)
        { t.hash() } -> std::convertible_to<long>;         // hash() -> convertible to long
        { t.toString() } -> std::same_as<std::string>;     // toString() -> exactly std::string
    }
    && (!std::has_virtual_destructor_v<T>);                 // у типа не должно быть виртуального деструктора

// --- Примеры типов для тестирования ---

// Удачный пример: оба метода есть, hash возвращает тип, конвертируемый в long (здесь long), toString возвращает std::string
// Виртуального деструктора нет
struct GoodType {
    long hash() const { return 42L; }
    std::string toString() const { return "Good"; }
};

// Пример: hash возвращает double — double конвертируется в long, поэтому условие convertible_to<long> выполняется
// toString возвращает std::string — выполняется. Нет виртуального деструктора -> проходит
struct GoodType2 {
    double hash() const { return 3.14; }          // double -> convertible to long
    std::string toString() const { return "G2"; }
};

// Плохой пример: toString возвращает std::string_view (не std::string), поэтому std::same_as<std::string> -> false
struct BadToString {
    long hash() const { return 1L; }
    std::string_view toString() const { return "bad"; } // не std::string
};

// Плохой пример: имеет виртуальный деструктор — должен провалиться по условию отсутствия виртуального деструктора
struct Base {
    virtual ~Base() = default;
};
struct BadVirtual : Base {
    long hash() const { return 123; }
    std::string toString() const { return "badvirt"; }
};

// Функция, ограниченная концептом — будет компилироваться только для типов, удовлетворяющих ComplexConcept
template<ComplexConcept T>
void useComplexConcept(const T& obj) {
    std::cout << "hash -> " << static_cast<long>(obj.hash()) << ", toString -> " << obj.toString() << "\n";
}

int main() {
    GoodType g1;
    useComplexConcept(g1);   // OK

    GoodType2 g2;
    useComplexConcept(g2);   // OK (hash возвращает double, но convertible_to<long> позволяет)

    // Следующие вызовы закомментированы, потому что они не компилируются (показаны для демонстрации):
    //
    // BadToString bts;
    // useComplexConcept(bts); // Ошибка компиляции: toString возвращает std::string_view, а не std::string (std::same_as<std::string> ложно)
    // //
    // BadVirtual bv;
    // useComplexConcept(bv);  // Ошибка компиляции: у типа есть виртуальный деструктор (std::has_virtual_destructor_v<T> == true)
    // //
    // проверка концепт через static_assert:
    static_assert(ComplexConcept<GoodType>, "GoodType должен удовлетворять ComplexConcept");
    static_assert(ComplexConcept<GoodType2>, "GoodType2 должен удовлетворять ComplexConcept");
    static_assert(!ComplexConcept<BadToString>, "BadToString НЕ должен удовлетворять ComplexConcept");
    static_assert(!ComplexConcept<BadVirtual>, "BadVirtual НЕ должен удовлетворять ComplexConcept");

    return 0;
}