#include <ios>
struct Derived : std::ios_base {
    static void (std::ios_base::*get())() { return &Derived::_Init; }
};
// FUNCTION: 0x00407C50 std::ios_base::_Init
void (std::ios_base::*init_ptr)() = Derived::get();
