// Candidate for 0x007E71C0 CProjectile::QueueAbilityCastImpact.
#include <windows.h>
#include <xmmintrin.h>

namespace Math { struct Vector4f { float x, y, z, w; }; }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
};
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

class Quaternion {
public:
    float x,y,z,w;
    Math::Vector4f* GetYAxis(Math::Vector4f* out);
};

struct Abilities {
    bool SetItemObjectForAbility(void* data, int ability, int objectId, int index);
};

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

struct CastRecord {
    int f0;
    int f4;
    int f8;
    char pad[0x3c - 0xc];
    int f3c;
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
        ab->SetItemObjectForAbility(ev, piVar1->f0, piVar1->f3c, 1);
    }
    ev->SetInteger(0, piVar1->f0);
    ev->SetInteger(1, piVar1->f8);
    ev->SetVector(0, &position);
    ev->SetVector(1, GetModelRotation(&rotation)->GetYAxis(&yAxis));
    if (hitObjects == 0) {
        ev->SetObject(2, piVar1->f4);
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
