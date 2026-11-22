// Candidate for 0x0079B0B0 CCTrigger::CCTrigger. Check: python tools/daocheck.py <this file>
#include <string>
#include <intrin.h>

#include "CGameObject.h"
// The sound object's table inherits both IAttribute implementations.
// Consume the header's pure specifiers without changing either slot.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// These headers carry different views of the same helper classes.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}

#define Stub EffectListStub
#define std EffectContainers
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef std
#undef Stub
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}
namespace Math { class Vector4f; }
class CCObject;
class AIMaster {
public:
    int SetAILevel(CCObject* object, unsigned int level);
};

class CClientExoApp {
public:
    char pad[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B593FE;

namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: 
    virtual void* FindMember(unsigned int token);

    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);

    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad[(0x3C - sizeof(IAttribute) - sizeof(Messages::Observable)) / 4]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual void GetDebugString(void*);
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
    CCObject(unsigned char kind, int id); virtual ~CCObject(); virtual void SetId(int id); int pad[(0x440 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)) / 4];
};
class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger();
    virtual void SaveToStruct(void*);
    virtual int ReadFields(void*, void*, void*);
    std::wstring linkedTo;
    unsigned char linkedToFlags;
    unsigned char pad45D[3];
    std::wstring keyName;
    int autoRemoveKey;
    int trapOneShot;
    unsigned char cursor;
    unsigned char padc[3];
    float highlightHeight;
    int pointCount;
    Math::Vector4f* points;
    int outlineCount;
    unsigned int* outlineIndices;
    int pad49C;
    int creatorId;
    int unk4A4;
    int unk4A8;
    unsigned short unk4AC;
    unsigned short pad4AE;
    std::vector<unsigned int> unk4B0;
    float minX, maxX, minY, maxY;
    int unk4D0;
    int pad4D4[3];
    float unk4E0, unk4E4, unk4E8;
    int unk4EC;
    float unk4F0, unk4F4, unk4F8;
    int unk4FC;
    int spawnHandled;
};

#pragma inline_depth(0)
// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger() : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0),
    highlightHeight(0.1f), pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1),
    unk4A4(-1), unk4A8(-1), unk4AC(0), unk4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), unk4D0(0)
{
    unk4E0 = 0.0f;
    unk4E4 = 0.0f;
    unk4E8 = 0.0f;
    unk4F0 = 0.0f;
    unk4F4 = 0.0f;
    unk4F8 = 0.0f;
    *(volatile int*)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}
