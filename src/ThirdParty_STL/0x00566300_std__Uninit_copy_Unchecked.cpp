#include <memory>
namespace std { struct wstring { int pad[7]; wstring(const wstring&); ~wstring(); }; }
namespace GraphicsStructures { struct ModelExport { std::wstring name; int pad[3]; ~ModelExport() {} }; }
namespace std {
template<class I, class O> O __cdecl _Uninit_copy_Unchecked(I first, I last, O dest) {
    O initial = dest;
    try {
        while (first != last) {
            _Construct(&*dest, *first);
            dest = (O)((char*)dest + 0x28);
            first = (I)((char*)first + 0x28);
        }
    } catch (...) {
        for (; initial != dest; ++initial) initial->~ModelExport();
        throw;
    }
    return dest;
}
}
// FUNCTION: 0x00566300 std::_Uninit_copy_Unchecked<GraphicsStructures::ModelExport*,GraphicsStructures::ModelExport*>
template GraphicsStructures::ModelExport* std::_Uninit_copy_Unchecked<GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*>(GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*);







