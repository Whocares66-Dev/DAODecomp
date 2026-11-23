// Candidate for 0x006AF430 CCCreature::RaiseAbilityImpact.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
// Preserve out-of-line STL calls, including inside the temporary wrapper.
#pragma auto_inline(off)
#pragma inline_depth(0)
#include <string>
#include <memory>
#include <vector>
#include "ECBase/ECString.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
// Placement construction owns no allocation to release if construction throws.
// Force this overload inline while leaving the actual string constructor out of line.
__forceinline void* operator new(size_t, unsigned* p) { return p; }
// Word storage preserves the original frame without exposing basic_string internals.
// The wrapper supplies automatic destruction on normal exit and assignment failure.
class EventNameTemporary {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
public:
    __forceinline EventNameTemporary(const wchar_t* text) {
        new (storage) std::wstring(text);
    }
    __forceinline ~EventNameTemporary() {
        ((std::wstring*)storage)->std::wstring::~wstring();
    }
    __forceinline const std::wstring& get() const {
        return *(const std::wstring*)storage;
    }
};
namespace Math { struct Vector4f { float v[4]; }; }
// Supplement the partial CDataArrays declaration with the event setters.
#define GetFlag(indexType) GetFlag(indexType); void SetObject(unsigned, void*); void SetVector(unsigned, Math::Vector4f*)
// The effects header models its legacy vector separately from the CRT vector.
#define vector EffectsVector
#include "SEffectsHolder.h"
#undef vector
#undef GetFlag
#include "Abilities.h"
#include "AnimationEvent.h"

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    char pad0[0x10];
};
}
class AnimBase {
public:
    char pad0[0x13c];
    int animationId;
};
class CScriptEvent : public CDataArrays {
public:
    int type20;
    void* ptr24;
    void* ptr28;
    std::wstring name2c;
    char pad1[8];
    CScriptEvent();
};
typedef char CheckEventSize[sizeof(CScriptEvent) == 0x50 ? 1 : -1];
class FormPackage {
public:
    static void __cdecl WaitLoadedForAbility(int ability);
};
int __cdecl GetAbilityType(unsigned int ability, int hint);
class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};
class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    void* GetItemById(unsigned int id);
};
namespace Core {
class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};
}
extern CClientExoApp* g_clientExoApp;
class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr4;
    char pad1[0x70 - 0x14];
    char effects[sizeof(SEffectsHolder)];
    unsigned int* GetCastRecord();
    void RaiseAbilityImpact(CScriptEvent* param_1);
};
#pragma inline_depth(0)
#pragma auto_inline(off)
// FUNCTION: 0x006AF430
void CCCreature::RaiseAbilityImpact(CScriptEvent* param_1)
{
    unsigned int* rec = GetCastRecord();
    bool bVar6 = false;
    if (param_1 != 0)
    {
        int iVar3 = ((AnimationEvent*)param_1)->GetAnimationId();
        AnimBase* anim = (AnimBase*)((SEffectsHolder*)effects)->GetAnimation();
        bVar6 = iVar3 != anim->animationId;
    }
    if (rec[0] != 0 && !bVar6)
    {
        FormPackage::WaitLoadedForAbility(rec[0]);
        CScriptEvent* ev = new CScriptEvent();
        void* pvVar5 = (void*)attr4.Get();
        ev->type20 = 0x1f;
        ev->ptr24 = pvVar5;
        ev->SetObject(0, pvVar5);
        // This call site also passes the creature in ECX.
        typedef bool (__thiscall *SetItemWithContext)(CCCreature*, void*, int, int, int);
        reinterpret_cast<SetItemWithContext>(&Abilities::SetItemObjectForAbility)(this, ev, rec[0], rec[0xf], 1);
        ev->SetObject(2, (void*)rec[1]);
        ev->ptr28 = (void*)rec[1];
        unsigned int val = rec[0];
        ev->SetInteger(0, val);
        ev->SetInteger(1, rec[2]);
        unsigned int c = rec[3];
        rec[3] = c + 1;
        ev->SetInteger(2, c);
        if (rec[0xd] != 0)
        {
            int r = 0;
            if (((ECBase::ECString*)(rec + 8))->Find(L"Left", r))
                r = 1;
            ev->SetInteger(3, r);
        }
        ev->SetVector(0, (Math::Vector4f*)(rec + 4));
        {
            EventNameTemporary tmp(L"ability_core");
            ev->name2c = tmp.get();
        }
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr4.Get(), (int)attr4.Get(), 10, (int)ev);
        if (GetAbilityType(rec[0], 0) == 4)
        {
            void* item = g_clientExoApp->GetItemById(rec[0xf]);
            if (item != 0)
            {
                void* removed = (void*)attr4.Get();
                ((Core::Core*)((char*)item + 0x6ec))->VectorRemoveValue<void*>(&removed);
            }
        }
    }
}
