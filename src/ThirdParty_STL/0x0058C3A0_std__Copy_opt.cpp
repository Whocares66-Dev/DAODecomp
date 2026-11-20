// Candidate for 0x0058C3A0 std::_Copy_opt<GraphicsStructures::ModelNodeRecord *,GraphicsStructures::ModelNodeRecord *>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>
#include <memory>
#include <iterator>

namespace std {
// Stand-in for the game's wstring: 28 bytes, assignment is out of line.
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& o);
};
}

namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(const void* src);
};
}

namespace GraphicsStructures {
// 0x38-byte record: two ints, a wstring at +8, an int at +0x24, a 16-byte vector at +0x28.
struct ModelNodeRecord {
    int a;
    int b;
    std::wstring name;
    int c;
    Math::VectorUA4f v;
    ModelNodeRecord& operator=(const ModelNodeRecord& o) {
        a = o.a;
        b = o.b;
        name = o.name;
        c = o.c;
        v.Math::VectorUA4f::VectorUA4f(&o.v);
        return *this;
    }
};
}

// FUNCTION: 0x0058C3A0 std::_Copy_opt<GraphicsStructures::ModelNodeRecord *,GraphicsStructures::ModelNodeRecord *>
template GraphicsStructures::ModelNodeRecord* std::_Copy_opt(GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, GraphicsStructures::ModelNodeRecord*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
