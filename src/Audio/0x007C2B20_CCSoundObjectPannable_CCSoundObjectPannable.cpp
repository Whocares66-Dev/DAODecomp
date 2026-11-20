
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x007C2B20 CCSoundObjectPannable::CCSoundObjectPannable.
#include <xmmintrin.h>

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf18();
    virtual void* AsEffectsHolder();
    int unk4, unk8, unkC, unk10, unk14;
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); };
class NamedMemberLookup; class InternalStorage;
class ObserverNotification {
public:
    virtual ~ObserverNotification();
    int pad[13];
};
template<class A, class B, class C, class D> class Attribute : public IAttribute, public D {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int animId);
    unsigned char notify;
    unsigned char immediate;
    char pad[2];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void SetId(unsigned int id);
    virtual void vf18();
    virtual void* AsEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual unsigned int Get();
    virtual void PlayAnimation(unsigned int animId);
    virtual void QueueEffectAnimation();
    virtual ~CCObject();
    char pad0[0x440 - 0x78];
};

class CCSoundObject : public CCObject {
public:
    CCSoundObject(int objectId);
    virtual ~CCSoundObject();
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
    virtual void AIUpdate(float seconds);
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


