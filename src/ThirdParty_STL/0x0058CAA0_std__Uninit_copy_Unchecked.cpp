#include <memory>
namespace std { struct wstring { int pad[7]; wstring(const wstring&); ~wstring(); }; }
namespace GraphicsStructures {
struct ModelNodeRecord { int unk0, unk4; std::wstring name; int unk24; int vec[4]; ModelNodeRecord(const ModelNodeRecord&); ~ModelNodeRecord() {} };
struct ClothAttachment : ModelNodeRecord {};
}
namespace std {
template<class I, class O> O __cdecl _Uninit_copy_Unchecked(I first, I last, O dest) {
    O initial = dest;
    try {
        while (first != last) {
            _Construct(&*dest, *first);
            ++dest;
            ++first;
        }
    } catch (...) {
        for (; initial != dest; ++initial) initial->~ClothAttachment();
        throw;
    }
    return dest;
}
}
// FUNCTION: 0x0058CAA0 std::_Uninit_copy_Unchecked<GraphicsStructures::ClothAttachment*,GraphicsStructures::ClothAttachment*>
template GraphicsStructures::ClothAttachment* std::_Uninit_copy_Unchecked<GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment*>(GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment*, GraphicsStructures::ClothAttachment*);
