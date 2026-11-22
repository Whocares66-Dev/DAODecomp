// Candidate for 0x0079ADD0 CCTrigger::~CCTrigger.

#include <string>
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverBase
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
#include "CGameObject.h"

// These legacy headers have independent declarations for shared types.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "Messages/MessageReceiver.h"
#define vector EffectVector
// CCObject names this virtual slot StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef vector
namespace std {
template<> basic_string<wchar_t>::~basic_string();
template<> void vector<void*>::_Tidy() throw();
}

class AIMaster {
public:
    int ClearAILevel(void* object);
};

class CCModule {
public:
    void RemoveNamedSlot(void* a, int objectId);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

void operator_delete(void* p);

struct Vector4f {
    float v[4];
};

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
template<> class Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class AttrBase2 { public: virtual ~AttrBase2(); int unk4[13]; };
class SmartObject : public Messages::MessageObserver, public Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase2 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual ~CCObject();
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual void GetDebugString(void* outString);
    virtual void QueueEffectAnimation(CGameEffect* effect);
    virtual void PlayAnimation(unsigned int animId);
    virtual int StartEffectVfx(void* effect);
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);
    virtual void ApplyCameraShake(void* effect);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    int pad0[(0xb8 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)) / 4];
    int namedSlotB8;
    int pad1[(0x440 - 0xbc) / 4];
    void ReleaseAnimation();
    int GetArea();
};

class CCTrigger : public CCObject {
public:
    virtual ~CCTrigger();
    virtual void SaveToStruct(void* saveBlock);
    virtual int ReadFields(void* a1, void* a2, void* a3);
    std::wstring linkedTo;
    int pad2;
    std::wstring keyName;
    int pad3[(0x490 - 0x47c) / 4];
    Vector4f* points;
    int pad4;
    unsigned int* outlineIndices;
    int pad5[(0x4b0 - 0x49c) / 4];
    std::vector<void*> vec;
    void RemoveFromArea();
};

// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        m->RemoveNamedSlot(&this->namedSlotB8, CGameObject_data.Get());
    }
    if (this->GetArea() != 0) {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
    if (this->points != 0) {
        operator_delete(this->points);
        this->points = 0;
    }
    if (this->outlineIndices != 0) {
        operator_delete(this->outlineIndices);
        this->outlineIndices = 0;
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
}
