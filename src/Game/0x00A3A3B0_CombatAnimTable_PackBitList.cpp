#include <intrin.h>
#include <string.h>
// Candidate for 0x00A3A3B0 CombatAnimTable::PackBitList.

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    __forceinline unsigned int count() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline const T& operator[](unsigned int i) const {
        if (!(i < count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class CombatAnimTable {
public:
    int pad0[0x14 / 4];
    int firstWidths[4];     // +0x14 std::vector<unsigned int> stand-in
    int thirdWidths[4];     // +0x24
    int secondWidths[4];    // +0x34
    int thirdBits;          // +0x44
    int firstBits;          // +0x48
    int secondBits;         // +0x4C

    static unsigned int __stdcall PackBitList(const std::vector<unsigned int>& values, const std::vector<unsigned int>& widths, int totalBits);
};

__forceinline const unsigned int* WidthOrDefault(const std::vector<unsigned int>* v, unsigned int i)
{
    if (i < v->count()) {
        return &(*v)[i];
    }
    return (unsigned int*)&ECBase::ECDynArray<int>::s_default;
}

__forceinline unsigned int* ElementOrDefault(const std::vector<unsigned int>* v, unsigned int i)
{
    unsigned int* first = const_cast<unsigned int* const volatile&>(v->first);
    if (i < (first ? (unsigned int)(v->last - first) : 0)) {
        _WriteBarrier();
        return first + i;
    }
    return (unsigned int*)&ECBase::ECDynArray<int>::s_default;
}

__forceinline void OrInto(unsigned int* dst, unsigned int bits)
{
    *dst |= bits;
}

// FUNCTION: 0x00A3A3B0
unsigned int __stdcall CombatAnimTable::PackBitList(const std::vector<unsigned int>& values, const std::vector<unsigned int>& widths, int totalBits)
{
    unsigned int result = 0;
    int bits = totalBits;
    unsigned int* out = &result;
    unsigned int i = 0;
    std::vector<unsigned int>* vals = (std::vector<unsigned int>*)&values;
    if (i < vals->size()) {
        std::vector<unsigned int>* wids = (std::vector<unsigned int>*)&widths;
        do {
            bits -= *WidthOrDefault(wids, i);
            unsigned int v = *ElementOrDefault(vals, i);
            i++;
            OrInto(out, v << bits);
        } while (i < vals->size());
    }
    return result;
}

