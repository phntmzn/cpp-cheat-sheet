// C++ Types Cheat Sheet (as code)
// Paste into a .cpp file and keep it as a reference.

#include <cstdint>   // std::int32_t, std::uint64_t, ...
#include <cstddef>   // std::size_t
#include <string>    // std::string, std::string_view
#include <string_view>
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <optional>
#include <variant>
#include <any>
#include <memory>
#include <functional>

int main() {
    // =========================
    // 1) Fundamental types
    // =========================
    bool b = true;

    char c = 'A';              // 1 byte character (signedness of plain char is implementation-defined)
    signed char sc = -1;
    unsigned char uc = 255;

    short s = -123;
    int i = 42;
    long l = 123456L;
    long long ll = 123456789LL;

    unsigned int ui = 42u;
    unsigned long long ull = 123ull;

    float f = 3.14f;
    double d = 3.14159;
    long double ld = 3.141592653589793238L;

    // "no value" type:
    // void is used for functions that return nothing: void foo();

    // =========================
    // 2) Fixed-width integers (recommended when size matters)
    // =========================
    std::int8_t   i8  = -5;
    std::uint8_t  u8  = 250;
    std::int16_t  i16 = -1234;
    std::uint16_t u16 = 60000;
    std::int32_t  i32 = -123456;
    std::uint32_t u32 = 4000000000u;
    std::int64_t  i64 = -9'000'000'000LL;
    std::uint64_t u64 = 18'000'000'000ULL;

    // Common platform-sized types:
    std::size_t n = 0;          // sizes/indices (from <cstddef>)
    std::intptr_t  ip = 0;      // integer that can hold a pointer
    std::uintptr_t up = 0;

    // =========================
    // 3) Text / strings
    // =========================
    std::string name = "phntmzn";
    std::string_view view = name; // non-owning view (do not outlive 'name')

    // C++20+ Unicode code unit types:
    // char8_t, char16_t, char32_t

    // =========================
    // 4) Pointers & references
    // =========================
    int x = 10;

    int* px = &x;          // pointer
    int& rx = x;           // lvalue reference

    // const pointer patterns (classic)
    const int* p1 = &x;    // pointer to const int (can't write through p1)
    int* const p2 = &x;    // const pointer to int (can't change p2)
    const int* const p3 = &x; // both const

    // rvalue reference (move semantics)
    int&& rrx = 123;

    // =========================
    // 5) User-defined types
    // =========================
    struct Point {
        double x, y;
    };

    class Player {
    public:
        int hp = 100;
    };

    enum Direction { Left, Right };          // old enum (unscoped)
    enum class Color { Red, Green, Blue };   // scoped enum (preferred)

    Point p{1.0, 2.0};
    Player pl;

    // =========================
    // 6) Type deduction / aliases
    // =========================
    auto y = 5;           // y is int
    const auto& ry = y;   // const reference

    using i32_t = std::int32_t;
    i32_t score = 123;

    // =========================
    // 7) Common STL containers
    // =========================
    std::vector<int> v = {1, 2, 3};
    std::array<int, 3> a = {1, 2, 3};

    std::map<std::string, int> mp;
    std::unordered_map<std::string, int> um;

    // =========================
    // 8) Utility types
    // =========================
    std::optional<int> maybe = 7;  // may be empty: std::nullopt

    std::variant<int, std::string> either = "hello";

    std::any anything = 3.14;

    std::function<int(int)> fn = [](int z) { return z * 2; };

    // Smart pointers
    auto uptr = std::make_unique<int>(99);
    auto sptr = std::make_shared<int>(123);

    // Done (avoid unused warnings in real code by actually using variables)
    return 0;
}
