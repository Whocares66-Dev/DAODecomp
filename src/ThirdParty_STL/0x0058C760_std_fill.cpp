// Candidate for 0x0058C760 std::fill<GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>
#include <wchar.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
};
}

namespace Math {
class VectorUA4f {
public:
    int pad[4];
    VectorUA4f(const void* src);
};
}

namespace GraphicsStructures {
struct ClothAttachment {
    int unk0;
    int unk4;
    std::wstring unk8;
    int unk24;
    Math::VectorUA4f unk28;
    inline void operator=(const ClothAttachment& o) {
        unk0 = o.unk0;
        unk4 = o.unk4;
        unk8 = o.unk8;
        unk24 = o.unk24;
        unk28.Math::VectorUA4f::VectorUA4f(&o.unk28);
    }
};
}

// FUNCTION: 0x0058C760 std::_Fill<GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment>
template void std::_Fill<GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment>(GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment*, const GraphicsStructures::ClothAttachment&);
