#include "ECBase/ECString.h"
// Candidate for 0x0070B280 GameModeExplore::~GameModeExplore. Check: python tools/daocheck.py <this file>


namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void RegisterClass();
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
    virtual void RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace ECBase {
template<class K> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void* name);
};

template<class A, class B, class C, class D>
class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void*, unsigned int);
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public Messages::Observable {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~SmartObject();
};

class TokenManager {
public:
    int unk0;
    IAttribute tokenAttr;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    void SetObject(unsigned int, SmartObject*);
};
}


unsigned int Crc32Wide(void*, int);
namespace World { class HitResult { public: HitResult(); char pad[0x30]; }; }
class GameMode : public SmartData::SmartObject {
public:
 GameMode(int, void*); virtual ~GameMode();
 char pad[0x84-0x24];
};
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(const ECBase::ECString&); };
class SetQuickslotMessage;
struct Vector4f { float x,y,z,w; Vector4f() { x=0; y=0; z=0; } };
class GameModeExplore : public GameMode {
public:
 GameModeExplore(int, void*); virtual ~GameModeExplore();
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); 
 char pad84[0x1c]; Vector4f lastMoveDestination; int unkB0; float unkB4,unkB8; char padBC[0x10]; int cursorObject; void* cursorHit; bool groundWalkable; char padD5[11]; World::HitResult hits[32]; int hitCount; float pickTimer; int unk6E8,unk6EC,highlightedObject;
 static int s_guiTargetedPlayer, g_abilityTargeting, s_targetRadius, s_crossHairPosX, s_crossHairPosY, s_pendingTargetId, s_cameraPositionX,s_cameraPositionY,s_cameraOrientationY,s_cameraPivotPositionX,s_cameraPivotPositionY;
};
// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
template<class O> static __forceinline void RegisterTokenObject(const ECBase::ECString& name, O* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(h, object);
    tm->tokenAttr.SetMemberName((ECBase::ECString*)&name, h);
}
static __forceinline void RegisterNamedMember(SmartData::IAttribute* attr, const ECBase::ECString& name, void* member)
{
    unsigned int h = Crc32Wide((void*)name.c_str(), name.size());
    attr->AddMember(h, member);
    attr->SetMemberName((ECBase::ECString*)&name, h);
}
template<class T> static __forceinline void RegisterMessageText(const ECBase::ECString& name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

// FUNCTION: 0x00713920
GameModeExplore::GameModeExplore(int a, void* b) : GameMode(a,b), cursorObject(-1),cursorHit(0),groundWalkable(false),hitCount(0),pickTimer(0),unk6E8(-1),unk6EC(-1),highlightedObject(-1)
{
 unkB4=99999.0f; unkB8=0;
 RegisterTokenObject(L"GameModeExplore", this);
 RegisterNamedMember(this, L"GUITargetedPlayer", &s_guiTargetedPlayer);
 RegisterNamedMember(this, L"InTargetingMode", &g_abilityTargeting);
 RegisterNamedMember(this, L"TargetRadius", &s_targetRadius);
 RegisterNamedMember(this, L"CrossHairPosX", &s_crossHairPosX);
 RegisterNamedMember(this, L"CrossHairPosY", &s_crossHairPosY);
 RegisterNamedMember(this, L"PendingTargetID", &s_pendingTargetId);
 RegisterNamedMember(this, L"CameraPositionX", &s_cameraPositionX);
 RegisterNamedMember(this, L"CameraPositionY", &s_cameraPositionY);
 RegisterNamedMember(this, L"CameraOrientationY", &s_cameraOrientationY);
 RegisterNamedMember(this, L"CameraPivotPositionX", &s_cameraPivotPositionX);
 RegisterNamedMember(this, L"CameraPivotPositionY", &s_cameraPivotPositionY);
 *((char*)this+0x68)=0; *((char*)this+0x69)=1; *(int*)((char*)this+0x5c)=0;
 RegisterMessageText<SetQuickslotMessage>(L"SetQuickslotMessage");
}
