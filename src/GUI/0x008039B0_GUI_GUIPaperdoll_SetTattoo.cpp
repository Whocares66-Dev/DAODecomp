#include "ECBase/ECString.h"
#include <windows.h>
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void SetValue(bool flag);
};
}
extern char DAT_00c3955c;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0; T* first; T* last; int capacity;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned index) {
        if (index < size()) return checked(index);
        return *(T*)&DAT_00c3955c;
    }
};
}
namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x154];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr154;
    char pad1[0x280 - 0x158];
    float unk280; int unk284; float unk288;
    char pad2[0x2c0 - 0x28c];
    struct TattooEntry { ECBase::ECString name; int component; };
    ECBase::ECDynArray<TattooEntry> tattoos;
    void SetMorphMaterialFloat(void*,void*,int,float);
    void SetMorphTexture(const ECBase::ECString&,const ECBase::ECString&,const ECBase::ECString&);
    void QueueMorphUpdate(); void SetTattoo(float);
};
}
// The part and parameter names are the caller's temporaries (AGENTS.md's helper-with-literal rule).
static __forceinline void SetMaterialFloat(GUI::GUIPaperdoll* doll, const ECBase::ECString& part,
                                           const ECBase::ECString& parameter, int component, float value)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, component, value);
}
static __forceinline void SetTattooOpacity(GUI::GUIPaperdoll* doll, const ECBase::ECString& part,
                                           const ECBase::ECString& parameter, int component)
{
    doll->SetMorphMaterialFloat((void*)&part, (void*)&parameter, component, doll->unk288);
}

// FUNCTION: 0x008039B0
void GUI::GUIPaperdoll::SetTattoo(float value) {
    if(value == 0.0f) attr154.SetValue(false); else attr154.SetValue(true);
    if(tattoos.size() == 0) { unk280 = value; }
    else {
        int component = tattoos[(unsigned)unk280].component;
        SetMaterialFloat(this, L"FaceM1", L"mml_vTattooParameters", component, 0.0f);
        unk280 = value;
        TattooEntry& entry = tattoos[(unsigned)unk280];
        SetMorphTexture(L"FaceM1", L"mml_tTattooMask", entry.name);
        int component2 = tattoos[(unsigned)unk280].component;
        if(entry.name.size() > 0) {
            SetTattooOpacity(this, L"FaceM1", L"mml_vTattooParameters", component2);
        }
        QueueMorphUpdate();
    }
}
