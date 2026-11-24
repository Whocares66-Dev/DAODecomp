#include <string>
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace OnlineFeatures {
class AchievementInfo {
public:
    AchievementInfo(const AchievementInfo& src);
    std::wstring unk00;
    std::wstring unk1C;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3A;
    unsigned char unk3B;
    int unk3C;
    int unk40;
    int unk44;
    std::wstring unk48;
    std::wstring unk64;
    std::wstring unk80;
    std::wstring unk9C;
    std::wstring unkB8;
    std::wstring unkD4;
    std::wstring unkF0;
    unsigned char unk10C;
    unsigned char unk10D;
    unsigned char unk10E;
    unsigned char unk10F;
    int unk110;
    int unk114;
    unsigned char unk118;
    unsigned char unk119;
    unsigned char unk11A;
    unsigned char unk11B;
    int unk11C;
    int unk120;
};
}

// FUNCTION: 0x00474A90
OnlineFeatures::AchievementInfo::AchievementInfo(const OnlineFeatures::AchievementInfo& src)
    : unk00(src.unk00), unk1C(src.unk1C), unk38(src.unk38), unk3C(src.unk3C), unk40(src.unk40),
      unk44(src.unk44), unk48(src.unk48), unk64(src.unk64), unk80(src.unk80), unk9C(src.unk9C),
      unkB8(src.unkB8), unkD4(src.unkD4), unkF0(src.unkF0), unk10C(src.unk10C), unk10D(src.unk10D),
      unk10E(src.unk10E), unk10F(src.unk10F), unk110(src.unk110), unk114(src.unk114),
      unk118(src.unk118), unk11C(src.unk11C), unk120(src.unk120)
{
}
