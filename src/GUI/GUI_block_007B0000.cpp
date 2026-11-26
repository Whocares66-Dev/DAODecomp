#include "ECBase/ECString.h"
#include <string>

namespace ECResMan {
struct ResMan {
    bool ReleaseRim( const ECBase::ECString& name);
};
ResMan* Manager();
}

namespace CharGen {
extern wchar_t* s_rimNames[2];
extern unsigned s_rimCount;
void ReleaseRims();
}

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class Rec54 {
public:
    Rec54(const Rec54& src);
    std::wstring a;
    std::wstring b;
    std::wstring c;
};

class CCObject;

namespace SmartData {
class Attribute {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(int flag);
    class CCObject* Get();
    int pad[3];
};
}

class CCObject {
public:
    unsigned char HasAnimationModel();
    virtual void s0(int flag); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66();
};

namespace GUI {
// keeps its own GUIPaperdoll: C2621 member 'GUI::GUIPaperdoll::attr' of union 'GUI::GUIPaperdoll::<unnamed-tag>' has copy constructor
class GUIPaperdoll {
public:
    void RemovePaperCreature();
    char pad0[0x5c];
    SmartData::Attribute attr;   // +0x5c
    unsigned char flag6C;        // +0x6c
    char pad1[0x14];
    int field84;                 // +0x84
};
}

// From src/GUI/0x007B1880_CharGen_ReleaseRims.cpp
// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        ECResMan::Manager()->ReleaseRim(s_rimNames[i]);
    }
}

// From src/GUI/0x007B1AE0_Rec54_Rec54_constRec54.cpp
// FUNCTION: 0x007B1AE0
Rec54::Rec54(const Rec54& src) : a(src.a), b(src.b), c(src.c) {
}

// From src/GUI/0x007B2230_GUI_GUIPaperdoll_RemovePaperCreature.cpp
// FUNCTION: 0x007B2230
void GUI::GUIPaperdoll::RemovePaperCreature()
{
    if (attr.Get()) {
        CCObject* o = attr.Get();
        if (o->HasAnimationModel() && field84 != 0) {
            attr.Get()->s66();
            if (flag6C != 0) {
                CCObject* p = attr.Get();
                if (p) {
                    p->s0(1);
                }
            }
        }
        attr.s21(0);
    }
}
