// Candidate for 0x00759190 CCItem::ApplyProperty.
#include "CRules.h"
#pragma auto_inline(off)
#include "ECBase/ECString.h"
#pragma auto_inline(on)
// The effects header's minimal vector declaration is independent of the STL vector.
#define vector EffectsHeaderVector
#define _interlockedbittestandset effects_interlockedbittestandset
#define _interlockedbittestandreset effects_interlockedbittestandreset
// Complete the minimal header's operation declarations without changing its layout.
#define SetInteger SetFloat(int, float); void SetInteger
#define SetCreator(id) SetCreator(id); static void SetCreatorFromObjectId(CGameEffect*, int)
#include "SEffectsHolder.h"
#undef SetCreator
#undef SetInteger
#undef CGameEffect_STATIC_UNUSED
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef vector

extern "C" void __cdecl ReportInvalidParameter();
namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) ReportInvalidParameter();
        return *(first + n);
    }
    T* GetAtInline(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return &s_default;
    }
    T* GetAt(unsigned int index);
    T* first;
    T* last;
    static T s_default;
};
}
struct PropertyString;
__forceinline void* operator new(size_t, PropertyString* destination) { return destination; }
struct PropertyString {
    __declspec(align(4)) wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    __forceinline PropertyString() { ::new(this) std::wstring; }
    __declspec(noinline) ~PropertyString() { typedef std::wstring W; ((W*)storage)->~W(); }
};
class String {
public:
    ECBase::ECString ToLowerAscii();
};
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    int pad[4];
    T Get();
};
template<class T> class ArrayAttribute {
public:
    int pad[7];
    ECBase::ECDynArray<T>* GetArray();
};
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;
extern CRules* g_rules;


class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    int pad4;
    char pad8[0x70 - 8];
    char fxStorage[4];
};
class CCItem : public CCObject {
public:
    void SetPropertyEffectId(unsigned int index, int effectId);
    void SetPropertyVfxId(unsigned int index, int vfxId);
    void ApplyPropertyVfx(void* item, int index, unsigned int propertyId, int power);
    void ApplyProperty(CCObject* target, CCObject* item, int index);
    char pad74[0x680 - 0x74];
    SmartData::ArrayAttribute<IntAttr> properties;
    SmartData::ArrayAttribute<IntAttr> propertyPowers;
};
#pragma strict_gs_check(off)
// FUNCTION: 0x00759190
void CCItem::ApplyProperty(CCObject* target, CCObject* item, int index)
{
    unsigned int propertyId = properties.GetArray()->GetAtInline(index)->Get();
    C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
    int applyType = 0;
    table->GetIntByRowId(propertyId, 0x4fe5e973, &applyType);
    switch (applyType) {
    case 1: {
        int effectId = -1;
        int effectType = 0;
        table->GetIntByRowId(propertyId, 0x3ba07a8a, &effectType);
        if (effectType != 0) {
            CGameEffect* effect = new CGameEffect(effectType);
            effect->SetCreator(((IntAttr*)((char*)item + 4))->Get());
            effect->durationType = 4;
            float f0 = 0.0f;
            float f1 = 0.0f;
            int i0 = 0;
            int i1 = 0;
            table->GetIntByRowId(propertyId, 0xa3630beb, &i0);
            table->GetIntByRowId(propertyId, 0xba783aaa, &i1);
            table->GetFloatByRowId(propertyId, 0x861984a9, &f0);
            table->GetFloatByRowId(propertyId, 0x9f02b5e8, &f1);
            PropertyString str;
            table->GetStringByRowId(propertyId, 0x36001b03, &str);
            unsigned int crc = ((String*)&str)->ToLowerAscii().Crc32();
            if (crc == 0x861984a9) {
                f0 *= (float)propertyPowers.GetArray()->GetAt(index)->Get();
            } else if (crc == 0x9f02b5e8) {
                f1 *= (float)propertyPowers.GetArray()->GetAt(index)->Get();
            }
            effect->SetInteger(0, i0);
            effect->SetInteger(1, i1);
            effect->SetFloat(0, f0);
            effect->SetFloat(1, f1);
            ((SEffectsHolder*)target->fxStorage)->AddEffect(effect);
            effectId = *(int*)((char*)effect + 0x20);
        }
        SetPropertyEffectId(index, effectId);
        int vfxId = -1;
        int vfxType = 0;
        table->GetIntByRowId(propertyId, 0x9512145e, &vfxType);
        if (vfxType != 0) {
            CGameEffect* vfxEffect = new CGameEffect(4);
            if (vfxEffect != 0) {
                vfxEffect->durationType = 4;
                vfxEffect->SetInteger(0, vfxType);
                *(int*)((char*)vfxEffect + 0x44) = propertyId;
                CGameEffect::SetCreatorFromObjectId(vfxEffect, ((IntAttr*)((char*)item + 4))->Get());
                ((SEffectsHolder*)fxStorage)->AddEffect(vfxEffect);
                vfxId = *(int*)((char*)vfxEffect + 0x20);
            }
        }
        SetPropertyVfxId(index, vfxId);
        break;
    }
    case 2: {
        ApplyPropertyVfx(item, index, propertyId, propertyPowers.GetArray()->GetAtInline(index)->Get());
        break;
    }
    }
    vf64();
}
