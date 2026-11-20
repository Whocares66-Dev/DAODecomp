#include <algorithm>
#include <string>

template<> std::wstring& std::wstring::operator=(const std::wstring&);

struct Elem50 {
    std::wstring first;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    std::wstring second;
    int unk4C;

    Elem50& operator=(const Elem50& other) {
        first = other.first;
        unk1C = other.unk1C;
        unk20 = other.unk20;
        unk28 = other.unk28;
        unk2C = other.unk2C;
        second = other.second;
        return *this;
    }
};

namespace std {
template<>
void fill<Elem50*, Elem50>(Elem50* first, Elem50* last, const Elem50& value) {
    for (; first != last; ++first)
        *first = value;
}
}

// FUNCTION: 0x006CB9E0 std::fill<Elem50*,Elem50>
