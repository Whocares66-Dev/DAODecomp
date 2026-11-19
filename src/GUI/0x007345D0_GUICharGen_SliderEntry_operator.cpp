// Candidate for 0x007345D0 GUICharGen::SliderEntry::operator=.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace GUICharGen {
class SliderEntry {
public:
    SliderEntry& operator=(const SliderEntry& src);
    int unk0;
    unsigned char unk4;
    int unk8;
    std::wstring name;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2A;
    char pad2B[0x30 - 0x2B];
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    unsigned char unk40;
    float unk44;
    float unk48;
};
}

// FUNCTION: 0x007345D0
GUICharGen::SliderEntry& GUICharGen::SliderEntry::operator=(const SliderEntry& src)
{
    unk0 = src.unk0;
    unk4 = src.unk4;
    unk8 = src.unk8;
    name = src.name;
    unk28 = src.unk28;
    unk29 = src.unk29;
    unk2A = src.unk2A;
    unk30 = src.unk30;
    unk34 = src.unk34;
    unk38 = src.unk38;
    unk3C = src.unk3C;
    unk40 = src.unk40;
    unk44 = src.unk44;
    unk48 = src.unk48;
    return *this;
}
