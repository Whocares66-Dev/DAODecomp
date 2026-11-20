// Candidate for 0x0053E1A0 std::_Copy_opt<?*,?*>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <vector>
#include <algorithm>
#include <memory>
#include <utility>

// 32-byte element. Two float pairs with a user-defined assignment (copied member by member,
// as floats with fld/fstp) around four ints.
struct Vec2f {
    float x, y;
    Vec2f& operator=(const Vec2f& o) { x = o.x; y = o.y; return *this; }
};
struct Ints4 {
    int c, d, e, f;
};
struct Elem32 {
    Vec2f p;
    Ints4 i;
    float g, h;
};
// FUNCTION: 0x0053E1A0 std::_Copy_opt<?*,?*>
template Elem32* std::_Copy_opt(Elem32*, Elem32*, Elem32*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
