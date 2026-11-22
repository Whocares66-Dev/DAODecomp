
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007C2B20 CCSoundObjectPannable::CCSoundObjectPannable.
#include <xmmintrin.h>
// Isolate incompatible support declarations carried by the verified headers.
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
// Other matched SmartObject constructors inherit these two concrete methods.
// Turn the incorrect pure specifiers into static constants without changing layout.
#define HasMember(arg) HasMember(arg); static const int unusedPureHasMember
#define GetMemberId(arg) GetMemberId(arg); static const int unusedPureGetMemberId
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Stub EffectsStub
#define vector EffectsVector
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef vector
#undef Stub
#include "CGameObject.h"

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage;
class ObserverNotification {
public:
    virtual ~ObserverNotification();
    int pad[13];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void SetId(int id);
    virtual int vf18();
    virtual void* AsEffectsHolder();
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);
    virtual void GetStrikePoint(float* out, int unused);
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
    virtual int StartEffectVfx(void*);
    virtual int CreateVisual(int, int, int, int, int);
    virtual void ApplyCameraShake(void*);
    virtual int GetModelLodLevel();
    virtual int IsActive();
    virtual unsigned int Get();
    virtual void PlayAnimation(unsigned int animId);
    virtual void QueueEffectAnimation(CGameEffect* effect);
    virtual ~CCObject();
    char pad0[0x440 - 0x78];
};

class CCSoundObject : public CCObject {
public:
    CCSoundObject(int objectId);
    virtual ~CCSoundObject();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    char pad0[0x4b0 - 0x440];
};

__declspec(align(16)) struct Vec4f {
    Vec4f() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z, w;
};

class CCSoundObjectPannable : public CCSoundObject {
public:
    CCSoundObjectPannable(void* owner, int objectId);
    virtual ~CCSoundObjectPannable();
    virtual void vf44();
    float unk4B0;
    float unk4B4;
    void* owner4B8;
    int pad4BC;
    Vec4f vec4C0;
    float unk4D0;
};

// FUNCTION: 0x007C2B20
CCSoundObjectPannable::CCSoundObjectPannable(void* owner, int objectId)
    : CCSoundObject(objectId)
{
    owner4B8 = owner;
    unk4B4 = 1.0f;
    unk4B0 = 1.0f;
    Vec4f tmp;
    _mm_store_ps((float*)&vec4C0, _mm_load_ps((float*)&tmp));
    unk4D0 = 0.0f;
}


