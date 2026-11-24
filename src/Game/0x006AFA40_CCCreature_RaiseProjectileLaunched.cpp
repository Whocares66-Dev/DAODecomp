// Candidate for 0x006AFA40 CCCreature::RaiseProjectileLaunched.
#include "ECBase/ECString.h"

namespace std {
template<class T> class list {
public:
    T* front();
};

}

class LookAt {
public:
    char pad0[0xE];
    unsigned char shotLoaded;  // 0xE
};

class CDataArrays {
public:
    void SetObject(unsigned int index, void* value);
    void SetInteger(unsigned int index, int value);
    void SetVector(unsigned int index, void* value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int pad0[8];
    int type;       // 0x20
    unsigned int creator;  // 0x24
    int pad1[0x50 / 4 - 10];
};

class CClientExoApp {
public:
    void* GetProjectileById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CastRecordHolder {
public:
    int* Get();
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class CCObject {
public:
    void* GetProjectileQueue();
    void DeliverEventScript(CScriptEvent** ev, ECBase::ECString* name);
    unsigned char RaiseProjectileLaunched(void* eventRecord);
};

class CCCreature : public CCObject {
public:
    int pad0;
    SmartData::Attribute field_0x4;
    LookAt* GetLookAt();
    void RaiseProjectileLaunched(void* eventRecord);
};

// The script name is the caller's temporary (no /GS buffer cookie).
static __forceinline void DeliverEventScriptNamed(CCCreature* self, CScriptEvent** ev, const ECBase::ECString& name)
{
    self->DeliverEventScript(ev, (ECBase::ECString*)&name);
}

// FUNCTION: 0x006AFA40
void CCCreature::RaiseProjectileLaunched(void* eventRecord)
{
    int* rec;
    GetLookAt()->shotLoaded = 0;
    std::list<unsigned int>* q = (std::list<unsigned int>*)GetProjectileQueue();
    unsigned int* id = (unsigned int*)q->front();
    void* proj = g_clientExoApp->GetProjectileById(*id);
    if (proj != 0) {
        rec = ((CastRecordHolder*)proj)->Get();
        if (rec != 0 && *rec != 0) {
            CScriptEvent* ev = new CScriptEvent();
            SmartData::Attribute* attr = &field_0x4;
            ev->type = 0x5d;
            ev->creator = attr->Get();
            ev->SetObject(0, (void*)attr->Get());
            ev->SetInteger(0, *rec);
            ev->SetVector(0, rec + 4);
            DeliverEventScriptNamed(this, &ev, L"ability_core");
        }
    }
    CCObject::RaiseProjectileLaunched(eventRecord);
}
