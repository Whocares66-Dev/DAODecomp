#include "Messages/Private/ObserverArray.h"
#include "CGameObject.h"
#include "Messages/MessageObserver.h"
// These legacy headers each carry private container and effect declarations.
// Keep the two sets separate from the standard library and from one another.
#include <intrin.h>
// Isolate the header's legacy helpers from MessageObserver's real STL types.
#include "Messages/Observable.h"
#define std SEffectsContainers
#define EffectsHolder SEffectsBase
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef EffectsHolder
#undef std
#define std EffectsContainers
#define CGameEffect HolderGameEffect
#define Stub HolderStub
#define EffectList HolderEffectList
#define EffectMatcher HolderEffectMatcher
#define EffectMatcherVector HolderEffectMatcherVector
#include "EffectsHolder.h"
#undef EffectMatcherVector
#undef EffectMatcher
#undef EffectList
#undef Stub
#undef CGameEffect
#undef std

template<> void std::vector<void*>::_Tidy() throw();

namespace ECBase {
template<class T> struct ECHashParams {};
template<class K,class V,class P> struct ECHashMap {};
}
namespace SmartData {
struct IAttribute; struct NamedMemberLookup;
// The named map policy is an interface-only specialization; the object-id
// specialization supplied by CGameObject.h owns inline storage instead.
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
// SmartObject shares the receiver and observer subobjects, rather than
// introducing another independent MessageReceiver vptr.
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    char pad40[0x30];
};
}
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIdAttribute;
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectAttributes;

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

class CCModule {
public:
    void RemoveNamedSlot(void* slot, unsigned int id);
};

class AIMaster {
public:
    int ClearAILevel(void* object);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    char pad1[0x1ac - 0xd0];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int DAT_00B5940C;
extern unsigned char DAT_00B59409;
void operator_delete(void* p);

class CCObject : public CGameObject, public SmartData::SmartObject,
                 public SEffectsHolder {
public:
    virtual ~CCObject();
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int);
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual int ReadFields(void*, void*, void*);
    virtual void GetDebugString(void*);
    char pad0[0x108 - (sizeof(CGameObject) + sizeof(SmartData::SmartObject) + sizeof(SEffectsHolder))];
    std::vector<void*> attachedIds;
    unsigned int attachedToId;
    char pad2[0x440 - 0x11c];
};

namespace Math { struct Vector4f; }

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0x4c8 - 0x440];
    Math::Vector4f* corners;
    char pad1[0x4e0 - 0x4cc];
    SEffectsContainers::vector<void*> stampedGridCells;
    virtual ~CCAreaOfEffectObject();
    virtual void SaveToStruct(void*);
    void FreeStateBuffers();
    void RemoveFromArea();
};

// FUNCTION: 0x007E5770
CCAreaOfEffectObject::~CCAreaOfEffectObject()
{
    CGameObject* obj;
    this->FreeStateBuffers();
    if (this->attachedToId != DAT_00B5940C) {
        CGameObjectArray* objects = g_clientExoApp->stubObject;
        if (objects->GetGameObject(this->attachedToId, &obj) == DAT_00B59409) {
            CGameObject* o = (CGameObject*)obj;
            void* p = (void*)o->vf10();
            if (p != 0) {
                {
                    void* item = (void*)((ObjectIdAttribute*)((char*)this + 4))->Get();
                    reinterpret_cast<Core::VectorOps<void*>*>((char*)p + 0xb98)->VectorRemoveValue(item);
                }
                {
                    void* item = (void*)((ObjectIdAttribute*)((char*)this + 4))->Get();
                    std::vector<void*>* ids = (std::vector<void*>*)((char*)p + 0x108);
                    if (ids->size() != 0) reinterpret_cast<Core::VectorOps<void*>*>(ids)->VectorRemoveValue(item);
                }
            }
        }
    }
    this->RemoveFromArea();
    if (this->corners != 0) {
        operator_delete(this->corners);
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        module->RemoveNamedSlot((char*)this + 0xb8, ((ObjectIdAttribute*)((char*)this + 4))->Get());
    }
}
