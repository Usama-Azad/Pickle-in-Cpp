// Minimal dependency-free tests. Run from any directory; files are created in the CWD.
#include <array>
#include <cstdio>
#include <iostream>
#include <string>

#include "pickle.h"

static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << "FAIL line " << __LINE__ << ": " #cond << "\n";     \
            ++failures;                                                      \
        }                                                                    \
    } while (0)

#define CHECK_THROWS(expr, ExType)                                           \
    do {                                                                     \
        bool caught = false;                                                 \
        try { expr; } catch (const ExType &) { caught = true; }              \
        CHECK(caught);                                                       \
    } while (0)

struct Point { int x; double y; char tag; };

int main()
{
    usa::Pickle p;

    // single object round-trip (std::array)
    std::array<int, 100> a, b{};
    for (int i = 0; i < 100; i++) a[i] = i * i;
    p.dump("t_array", a);
    p.load("t_array", b);
    CHECK(a == b);

    // plain struct round-trip
    Point pt{7, 3.5, 'z'}, pt2{};
    p.dump("t_point", pt);
    p.load("t_point", pt2);
    CHECK(pt2.x == 7 && pt2.y == 3.5 && pt2.tag == 'z');

    // C array round-trip
    int arr[5] = {1, 2, 3, 4, 5}, arr2[5] = {};
    p.dumps("t_carray", arr);
    p.loads("t_carray", arr2);
    for (int i = 0; i < 5; i++) CHECK(arr[i] == arr2[i]);

    // dumps twice must REPLACE, not append (old versions appended)
    int first[3] = {9, 9, 9}, second[3] = {1, 2, 3}, out[3] = {};
    p.dumps("t_replace", first);
    p.dumps("t_replace", second);
    p.loads("t_replace", out);
    CHECK(out[0] == 1 && out[1] == 2 && out[2] == 3);

    // errors
    CHECK_THROWS(p.dump("bad.name", a), file_name_error);
    CHECK_THROWS(p.load("star*", a), file_name_error);
    CHECK_THROWS(p.load("does_not_exist_xyz", a), file_open_error);

    // file shorter than target -> read error
    int small = 1;
    std::array<int, 100> big{};
    p.dump("t_small", small);
    CHECK_THROWS(p.load("t_small", big), file_read_error);

    // const and temporary-free usage
    const std::array<int, 3> c = {1, 2, 3};
    p.dump("t_const", c);

    for (const char *f : {"t_array", "t_point", "t_carray", "t_replace", "t_small", "t_const"})
        std::remove((std::string(f) + ".bin").c_str());

    if (failures == 0) std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
