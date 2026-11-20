#include <algorithm>
#include <string>

// The game calls the string assignment out of line.
template<> std::wstring& std::wstring::operator=(const std::wstring&);

namespace GUICharGen {
struct SliderEntry {
    int unk0;

    // This grouping preserves VC8's synthesized assignment for the remaining fields.
    struct {
        unsigned char unk4;
        int unk8;
        std::wstring name;
        unsigned char unk28, unk29, unk2A;
        unsigned : 32; // Unassigned padding at +0x2c.
        int unk30, unk34, unk38, unk3C;
        unsigned char unk40;
        float unk44, unk48;
        unsigned : 32; // Unassigned padding at +0x4c.
    } unk4;

    __forceinline SliderEntry& operator=(const SliderEntry& src) {
        unk0 = src.unk0;
        unk4 = src.unk4;
        return *this;
    }
};
typedef char SliderEntrySizeCheck[sizeof(SliderEntry) == 0x50 ? 1 : -1];
}

// FUNCTION: 0x00734640 std::_Copy_backward_opt
template GUICharGen::SliderEntry* __cdecl std::_Copy_backward_opt(
    GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, GUICharGen::SliderEntry*,
    std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
