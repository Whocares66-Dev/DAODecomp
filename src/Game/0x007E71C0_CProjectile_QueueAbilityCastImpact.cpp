// Candidate for 0x007E71C0 CProjectile::QueueAbilityCastImpact.
#include <intrin.h>
#include <xmmintrin.h>
#include "Abilities.h"
#include "Quaternion.h"
// CastRecord's private vector declaration predates the shared math header.
#define Vector4f CastRecordVector4f
// Complete the partial std::wstring declaration at the trailing 's' of
// operator=(const wchar_t* s). The overload adds no data members.
#define s s); wstring(const wchar_t* s
#include "CastRecord.h"
#undef s
#undef Vector4f

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    __forceinline unsigned count() const { return first ? (unsigned)(last - first) : 0; }
    __forceinline T& operator[](unsigned i) { if (!(i < count())) _invalid_parameter_noinfo(); T*& p = first; p = p; return p[i]; }
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
 static T s_default;
 __forceinline T& operator[](unsigned i) {
  if (i < this->count()) return std::vector<T>::operator[](i);
  return s_default;
 }
};
}

#include "CGameObject.h"

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIdAttribute;

class CDataArrays {
public:
    char pad[0x20];
    void SetObject(unsigned int index, unsigned int value);
    void SetInteger(unsigned int index, int value);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned creator;
    int unk28;
    std::wstring ownScript;
    char pad3[0x50 - 0x2c - 0x1c];
};

struct AIMaster {
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};
struct CClientExoApp {
    char pad[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

struct CastRecordHolder { CastRecord* Get(); };

class CProjectile {
public:
    char pad0[4];
    ObjectIdAttribute field4;
    char pad1[0x120 - 4 - sizeof(ObjectIdAttribute)];
    Math::Vector4f position;
    char pad2[0x4c4 - 0x130];
    unsigned int eventTargetId;

    CastRecord* GetRecordHolder();
    Quaternion* GetModelRotation(Quaternion* out);
    void QueueAbilityCastImpact(CGameObject* receiver, ECBase::ECDynArray<unsigned int>* hitObjects);
};

namespace ECBase { }

// FUNCTION: 0x007E71C0
void CProjectile::QueueAbilityCastImpact(CGameObject* receiver, ECBase::ECDynArray<unsigned int>* hitObjects)
{
    Quaternion rotation;
    __declspec(align(16)) Math::Vector4f yAxis;
    CastRecord* piVar1 = ((CastRecordHolder*)this)->Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x1f;
    ev->creator = ((ObjectIdAttribute*)&field4)->Get();
    ev->SetObject(0, eventTargetId);
    ev->SetObject(1, 0xffffffff);
    Abilities* ab = (Abilities*)receiver->vf10();
    if (ab != 0) {
        // The legacy caller also passes the ability context in ECX; the
        // callee consumes the same four stack arguments as the static API.
        typedef bool (__thiscall *LegacySetItem)(Abilities*, void*, int, int, int);
        reinterpret_cast<LegacySetItem>(&Abilities::SetItemObjectForAbility)(ab, ev, piVar1->ability, piVar1->itemId, 1);
    }
    ev->SetInteger(0, piVar1->ability);
    ev->SetInteger(1, piVar1->result);
    ev->SetVector(0, &position);
    ev->SetVector(1, (Math::Vector4f*)GetModelRotation(&rotation)->GetYAxis((Vector3*)&yAxis));
    if (hitObjects == 0) {
        ev->SetObject(2, piVar1->targetId);
    } else {
        unsigned int i = 0;
        if (hitObjects->size() > 0) {
            unsigned int count;
            do {
                ev->SetObject(i + 2, (*hitObjects)[i]);
                i = i + 1;
                count = hitObjects->size();
            } while (i < count);
        }
    }
    {
        std::wstring tmp(L"ability_core");
        ev->ownScript = tmp;
    }
    int a5 = 10;
    (void)a5;
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0,
        ((ObjectIdAttribute*)((char*)receiver + 4))->Get(),
        ((ObjectIdAttribute*)((char*)receiver + 4))->Get(),
        10, (int)ev);
}
