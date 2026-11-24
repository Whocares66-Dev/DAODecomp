#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);
namespace std {


template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

struct PrereqItem {
    int pad[1];
};

struct AddInXmlEntry {
    std::wstring w0;
    std::wstring w1;
    std::wstring w2;
    std::wstring w3;
    std::wstring w4;
    std::wstring w5;
    std::wstring w6;
    std::wstring w7;
    std::wstring w8;
    std::wstring w9;
    std::wstring w10;
    std::wstring w11;
    std::wstring w12;
    int unk16C;
    int unk170;
    int unk174;
    unsigned char unk178;
    unsigned char unk179;
    unsigned char unk17A;
    unsigned char pad17B;
    int unk17C;
    int unk180;
    std::wstring w13;
    std::wstring w14;
    std::wstring w15;
    std::wstring w16;
    std::wstring w17;
    std::wstring w18;
    std::wstring w19;
    std::wstring w20;
    std::wstring w21;
    std::wstring w22;
    std::vector<PrereqItem> prereqs;
    int unk2AC;
    int unk2B0;
    int unk2B4;
    int unk2B8;
    int unk2BC;
    int unk2C0;
    AddInXmlEntry(const AddInXmlEntry& other);
};

// FUNCTION: 0x005F2A90
AddInXmlEntry::AddInXmlEntry(const AddInXmlEntry& other)
    : w0(other.w0), w1(other.w1), w2(other.w2), w3(other.w3), w4(other.w4),
      w5(other.w5), w6(other.w6), w7(other.w7), w8(other.w8), w9(other.w9),
      w10(other.w10), w11(other.w11), w12(other.w12),
      unk16C(other.unk16C), unk170(other.unk170), unk174(other.unk174),
      unk178(other.unk178), unk179(other.unk179), unk17A(other.unk17A),
      unk17C(other.unk17C), unk180(other.unk180),
      w13(other.w13), w14(other.w14), w15(other.w15), w16(other.w16), w17(other.w17),
      w18(other.w18), w19(other.w19), w20(other.w20), w21(other.w21), w22(other.w22),
      prereqs(other.prereqs),
      unk2AC(other.unk2AC), unk2B0(other.unk2B0), unk2B4(other.unk2B4),
      unk2B8(other.unk2B8), unk2BC(other.unk2BC), unk2C0(other.unk2C0)
{
}
