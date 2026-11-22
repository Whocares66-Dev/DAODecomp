#include <memory>
#include "SmartData/TokenPath.h"
#pragma inline_depth(1)
namespace {
struct BlockA { int v[18]; };
struct BlockB { int v[9]; };
}
// FUNCTION: 0x005C6100 std::_Construct<SmartData::TokenPath,SmartData::TokenPath>
namespace std {
template<> void _Construct(SmartData::TokenPath* volatile storage, const SmartData::TokenPath& other) {
    SmartData::TokenPath* out = storage;

    ::new ((void*)out) wstring(other.text);
    if (out) {
        *reinterpret_cast<BlockA*>(&out->unk1C[0]) = *reinterpret_cast<const BlockA*>(&other.unk1C[0]);
        *reinterpret_cast<BlockB*>(&out->unk1C[18]) = *reinterpret_cast<const BlockB*>(&other.unk1C[18]);
        out->count = other.count;
    }
}
}



