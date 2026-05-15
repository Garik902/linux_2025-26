#include "allocator.h"

#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <string>
#include <cassert>

static void section(const char* title)
{
    std::cout << "\n╔══════════════════════════════════════╗\n";
    std::cout << "║  " << title << "\n";
    std::cout << "╚══════════════════════════════════════╝\n";
}

void test_direct_api()
{
    section("1. Direct allocate / deallocate");

    hw16::allocator<int> alloc;

    int* p = alloc.allocate(5);
    assert(p != nullptr);

    for (int i = 0; i < 5; ++i) p[i] = i * 10;
    for (int i = 0; i < 5; ++i)
        std::cout << "  p[" << i << "] = " << p[i] << '\n';

    alloc.deallocate(p, 5);

    int* q = alloc.allocate(0);
    assert(q == nullptr);
    std::cout << "  allocate(0) returned nullptr — OK\n";
}

void test_vector()
{
    section("2. std::vector<int, hw16::allocator<int>>");

    using MyVec = std::vector<int, hw16::allocator<int>>;
    MyVec v;
    v.reserve(4);

    for (int i = 1; i <= 6; ++i) v.push_back(i * 100);

    std::cout << "  vector contents: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}

void test_list()
{
    section("3. std::list<std::string, ...>");

    using MyList = std::list<std::string, hw16::allocator<std::string>>;
    MyList lst;
    lst.push_back("alpha");
    lst.push_back("beta");
    lst.push_back("gamma");

    std::cout << "  list contents: ";
    for (const auto& s : lst) std::cout << s << ' ';
    std::cout << '\n';
}

void test_map()
{
    section("4. std::map<int,int, ...>");

    using MyMap = std::map<int, int,
                           std::less<int>,
                           hw16::allocator<std::pair<const int, int>>>;
    MyMap m;
    m[1] = 10;
    m[2] = 20;
    m[3] = 30;

    std::cout << "  map contents: ";
    for (auto& [k, v] : m) std::cout << '{' << k << ',' << v << "} ";
    std::cout << '\n';
}

void test_equality()
{
    section("5. Equality operators");

    hw16::allocator<int>    a1, a2;
    hw16::allocator<double> a3;

    assert(a1 == a2);
    assert(!(a1 != a2));
    assert(a1 == a3);
    assert(!(a1 != a3));

    std::cout << "  All equality assertions passed.\n";
}

void test_overflow()
{
    section("6. Overflow -> std::bad_alloc");

    hw16::allocator<int> alloc;
    try {
        [[maybe_unused]] int* p =
            alloc.allocate(std::numeric_limits<std::size_t>::max());
        std::cout << "  ERROR: should have thrown!\n";
    }
    catch (const std::bad_alloc&) {
        std::cout << "  Caught std::bad_alloc — overflow guard works.\n";
    }
}

int main()
{
    std::cout << "=== HW #16: custom allocator demo ===\n";

    test_direct_api();
    test_vector();
    test_list();
    test_map();
    test_equality();
    test_overflow();

    std::cout << "\n=== All tests passed ✓ ===\n";
    return 0;
}