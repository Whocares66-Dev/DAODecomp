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

// FUNCTION: 0x005657E0 std::_Copy_opt<GraphicsStructures::ModelExport*,GraphicsStructures::ModelExport*,std::_Nonscalar_ptr_iterator_tag>
template GraphicsStructures::ModelExport* std::_Copy_opt<GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*, std::_Nonscalar_ptr_iterator_tag>(GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*, GraphicsStructures::ModelExport*, std::_Nonscalar_ptr_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
