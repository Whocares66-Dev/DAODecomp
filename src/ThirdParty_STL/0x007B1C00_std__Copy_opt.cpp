#include <algorithm>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std { struct wstring { wstring& operator=(const wstring&); char pad[0x1c]; }; }
namespace Math {  }
struct Rec4C {
    std::wstring name;
    std::wstring other;
    int unk38;
    Math::VectorUA4f vec;
    Rec4C& operator=(const Rec4C& src) {
        name = src.name;
        other = src.other;
        unk38 = src.unk38;
        vec.VectorUA4f::VectorUA4f(src.vec);
        return *this;
    }
};
// FUNCTION: 0x007B1C00 std::_Copy_opt<Rec4C>
template Rec4C* std::_Copy_opt<Rec4C*, Rec4C*, std::random_access_iterator_tag>(Rec4C*, Rec4C*, Rec4C*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
