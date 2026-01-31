// cpp_cheat_sheet.cpp  (C++17+)
// Paste into a file and compile:  g++ -std=c++17 cpp_cheat_sheet.cpp -O2 && ./a.out

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <set>
#include <optional>
#include <variant>
#include <tuple>
#include <algorithm>
#include <numeric>
#include <memory>
#include <cstdint>

using std::cout;
using std::string;
using std::vector;

// -------------------------
// 1) Functions
// -------------------------
int add(int a, int b) { return a + b; }

template <class T>
T clamp01(T x) { return (x < 0) ? 0 : (x > 1) ? 1 : x; }

// -------------------------
// 2) Struct / class
// -------------------------
struct Point {
    double x{0}, y{0};

    double len2() const { return x * x + y * y; }  // const method
    void move(double dx, double dy) { x += dx; y += dy; }
};

// -------------------------
// 3) Enum
// -------------------------
enum class Mode : std::uint8_t { Off, On };

// -------------------------
// 4) RAII example (resource managed by object lifetime)
struct FileGuard {
    explicit FileGuard(const string& name) : name(name) { cout << "open " << name << "\n"; }
    ~FileGuard() { cout << "close " << name << "\n"; }
    string name;
};

// -------------------------
// 5) Variant visitor helper
template<class... Ts> struct Overload : Ts... { using Ts::operator()...; };
template<class... Ts> Overload(Ts...) -> Overload<Ts...>;

int main() {
    // =========================
    // A) Basics + types
    // =========================
    bool b = true;
    int i = 42;
    double d = 3.14;
    char c = 'A';

    // fixed width ints
    std::int32_t i32 = -123;
    std::uint64_t u64 = 123456789ULL;

    cout << b << " " << i << " " << d << " " << c << " " << i32 << " " << u64 << "\n";

    // =========================
    // B) const / constexpr
    // =========================
    const int k = 5;
    constexpr int ck = 10;
    (void)k; (void)ck;

    // =========================
    // C) Strings
    // =========================
    const char* cstr = "hello";     // C-string
    string s = "hi";
    s += " there";
    cout << cstr << " | " << s << "\n";

    // =========================
    // D) Pointers & references
    // =========================
    int x = 10;
    int* p = &x;
    int& r = x;          // alias

    *p += 1;
    r += 1;
    cout << "x=" << x << "\n";

    const int* pc = &x;  // pointer to const int (can't modify *pc)
    int* const cp = &x;  // const pointer (can't change cp)
    (void)pc; (void)cp;

    // =========================
    // E) Arrays / vector
    // =========================
    int carr[3] = {1,2,3};                  // C array (fixed)
    std::array<int,3> a = {1,2,3};          // safer fixed
    vector<int> v = {1,2,3};                // dynamic
    v.push_back(4);

    cout << "carr[0]=" << carr[0] << " a[0]=" << a[0] << " v.size=" << v.size() << "\n";

    // range-for
    for (int n : v) cout << n << " ";
    cout << "\n";

    // =========================
    // F) Containers
    // =========================
    std::map<string,int> ordered = {{"a",1},{"b",2}};                 // ordered keys
    std::unordered_map<string,int> hash = {{"x",9}};                  // hash table
    std::set<int> st = {3,1,2};                                       // ordered unique
    cout << "ordered[a]=" << ordered["a"] << " hash[x]=" << hash["x"] << " set.size=" << st.size() << "\n";

    // =========================
    // G) Algorithms (std::algorithm)
    // =========================
    std::sort(v.begin(), v.end());
    auto sum = std::accumulate(v.begin(), v.end(), 0);
    auto it = std::find(v.begin(), v.end(), 3);
    cout << "sorted sum=" << sum << " has3=" << (it != v.end()) << "\n";

    // erase-remove idiom (remove all 2s)
    v.erase(std::remove(v.begin(), v.end(), 2), v.end());

    // =========================
    // H) Tuples / structured bindings
    // =========================
    auto tp = std::make_tuple(1, 2.5, string("three"));
    auto [t0, t1, t2] = tp; // C++17
    cout << "tuple: " << t0 << " " << t1 << " " << t2 << "\n";

    // =========================
    // I) Optional
    // =========================
    std::optional<int> maybe = 7;
    cout << "maybe: " << (maybe ? std::to_string(*maybe) : string("none")) << "\n";

    // =========================
    // J) Variant (sum type)
    // =========================
    std::variant<int, string> var = string("hello");
    std::visit(Overload{
        [](int n){ cout << "var int " << n << "\n"; },
        [](const string& s){ cout << "var string " << s << "\n"; }
    }, var);

    // =========================
    // K) Lambdas
    // =========================
    auto sq = [](int n){ return n*n; };
    cout << "sq(5)=" << sq(5) << "\n";

    // =========================
    // L) Classes / methods
    // =========================
    Point pt{3,4};
    cout << "pt.len2=" << pt.len2() << "\n";
    pt.move(1, -2);
    cout << "pt=(" << pt.x << "," << pt.y << ")\n";

    // =========================
    // M) Smart pointers (ownership)
    // =========================
    auto up = std::make_unique<int>(123);              // unique ownership
    auto sp = std::make_shared<string>("shared");      // shared ownership
    cout << "*up=" << *up << " *sp=" << *sp << "\n";

    // =========================
    // N) RAII in action
    // =========================
    { FileGuard fg("data.txt"); /* do stuff */ }

    // =========================
    // O) Templates
    // =========================
    cout << "add=" << add(2,3) << " clamp01=" << clamp01(-5) << "\n";

    // =========================
    // P) Exceptions (basic)
    // =========================
    try {
        throw std::runtime_error("boom");
    } catch (const std::exception& e) {
        cout << "caught: " << e.what() << "\n";
    }

    // =========================
    // Q) I/O (basic)
    // =========================
    // std::cin >> x;              // read token
    // std::getline(std::cin, s);  // read line

    return 0;
}
