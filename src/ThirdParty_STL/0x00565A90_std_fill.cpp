#include <algorithm>
#include <string>

template<> std::wstring& std::wstring::operator=(const std::wstring&);

namespace GraphicsStructures {
struct ModelExport {
    std::wstring name;
    int unk1C;
    int unk20;
    int unk24;
    ModelExport& operator=(const ModelExport& other) {
        name = other.name;
        unk1C = other.unk1C;
        unk20 = other.unk20;
        unk24 = other.unk24;
        return *this;
    }
};
}

// FUNCTION: 0x00565A90 std::_Fill
template void std::_Fill(
    GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*,
    const GraphicsStructures::ModelExport&);






















