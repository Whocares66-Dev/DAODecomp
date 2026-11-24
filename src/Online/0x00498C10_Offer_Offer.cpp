#include "ECBase/ECString.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::basic_string<wchar_t>& std::basic_string<wchar_t>::operator=(const std::basic_string<wchar_t>&);



class Offer {
public:
    Offer(const std::wstring& p1, const std::wstring& p2, const std::wstring& p3, ECBase::ECString* p4,
          const std::wstring& p5, const std::wstring& p6, const std::wstring& p7, const std::wstring& p8,
          const std::wstring& p9, const std::wstring& p10, const std::wstring& p11, const std::wstring& p12,
          const std::wstring& p13, const std::wstring& p14,
          unsigned char p15, unsigned char p16, unsigned char p17);
    void MarkStaleIfOlderThanADay();
    std::wstring unk00;
    std::wstring unk1C;
    std::wstring unk38;
    int unk54;
    std::wstring unk58;
    std::wstring unk74;
    std::wstring unk90;
    std::wstring unkAC;
    std::wstring unkC8;
    std::wstring unkE4;
    std::wstring unk100;
    std::wstring unk11C;
    std::wstring unk138;
    std::wstring unk154;
    unsigned char unk170;
    unsigned char unk171;
    unsigned char unk172;
    unsigned char unk173;
};

// FUNCTION: 0x00498C10
Offer::Offer(const std::wstring& p1, const std::wstring& p2, const std::wstring& p3, ECBase::ECString* p4,
             const std::wstring& p5, const std::wstring& p6, const std::wstring& p7, const std::wstring& p8,
             const std::wstring& p9, const std::wstring& p10, const std::wstring& p11, const std::wstring& p12,
             const std::wstring& p13, const std::wstring& p14,
             unsigned char p15, unsigned char p16, unsigned char p17)
    : unk00(p1), unk1C(p2), unk38(p3), unk58(p5), unk74(p6), unk90(p7), unkAC(p8), unkC8(p9),
      unkE4(p10), unk100(p11), unk11C(p12), unk138(p13), unk154(p14)
{
    unk170 = p15;
    unk171 = p16;
    unk172 = p17;
    unk173 = 0;
    unk54 = p4->WideToLong();
    MarkStaleIfOlderThanADay();
}
