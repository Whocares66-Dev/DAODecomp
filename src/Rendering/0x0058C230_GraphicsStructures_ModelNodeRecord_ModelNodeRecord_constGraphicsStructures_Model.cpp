#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Math {

}

namespace GraphicsStructures {
class ModelNodeRecord {
public:
    ModelNodeRecord(const ModelNodeRecord& other);
    int unk0;
    int unk4;
    std::wstring name;
    int unk24;
    Math::VectorUA4f vec;
};
}

// FUNCTION: 0x0058C230
GraphicsStructures::ModelNodeRecord::ModelNodeRecord(const GraphicsStructures::ModelNodeRecord& other)
    : unk0(other.unk0), unk4(other.unk4), name(other.name), unk24(other.unk24), vec(other.vec)
{
}
