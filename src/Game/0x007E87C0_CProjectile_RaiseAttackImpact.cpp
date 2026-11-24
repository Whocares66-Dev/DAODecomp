// Candidate for 0x007E87C0 CProjectile::RaiseAttackImpact.

#include "SmartData/Attribute.h"
#include <vector>
#include "CGameObject.h"
#include "Quaternion.h"

struct ObjectId { unsigned int id; };

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void Clear(bool freeMemory);
    T& operator[](size_type i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(unsigned int index, unsigned int id);
    void SetInteger(unsigned int index, int value);
    void SetVector(unsigned int index, Math::Vector4f* value);
};

class CScriptEvent : public CDataArrays {
public:
    int type;
    unsigned int creator;
    unsigned int target;
    char pad1[0x50 - 0x2C];
    CScriptEvent();
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CProjectile : public CGameObject {
public:
    int pad1[(0x120 - sizeof(CGameObject)) / 4];
    Math::Vector4f position;         // 0x120
    int pad2[(0x4B0 - 0x130) / 4];
    int ammoBaseItem;                // 0x4B0
    int pad3[(0x4C4 - 0x4B4) / 4];
    unsigned int eventTargetId;      // 0x4C4
    int pad4[(0x4F8 - 0x4C8) / 4];
    ECBase::ECDynArray<ObjectId> onHitEvents;  // 0x4F8

    void* GetAttackRecord();
    Quaternion* GetModelRotation(Quaternion* out);
    void RaiseAttackImpact(CGameObject* object, ECBase::ECDynArray<unsigned int>* hitIds);
};

// FUNCTION: 0x007E87C0
void CProjectile::RaiseAttackImpact(CGameObject* object, ECBase::ECDynArray<unsigned int>* hitIds)
{
    int* rec = (int*)GetAttackRecord();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x1d;
    ev->creator = CGameObject_data.Get();
    ev->SetObject(0, eventTargetId);
    ev->SetInteger(0, rec[0]);
    ev->SetInteger(1, rec[2]);
    ev->SetInteger(2, ammoBaseItem);
    ev->SetVector(0, &position);
    __declspec(align(16)) Math::Vector4f yAxis;
    __declspec(align(16)) Quaternion rot;
    ev->SetVector(1, (Math::Vector4f*)GetModelRotation(&rot)->GetYAxis((Vector3*)&yAxis));
    if (hitIds == 0) {
        ev->SetObject(1, rec[1]);
    } else {
        for (unsigned int i = 0; i < hitIds->size(); ++i) {
            ev->SetObject(i + 1, (*hitIds)[i]);
        }
    }
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, object->CGameObject_data.Get(), object->CGameObject_data.Get(), 10, (int)ev);
    int code = rec[0];
    if (code != 0 && code != 3 && code != 5) {
        for (unsigned int k = 0; k < onHitEvents.size(); ++k) {
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, object->CGameObject_data.Get(), object->CGameObject_data.Get(), 10, (int)onHitEvents[k].id);
        }
        onHitEvents.Clear(false);
    }
}
