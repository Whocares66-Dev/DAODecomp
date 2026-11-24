#include "ECBase/ECString.h"
// Candidate for 0x0070B280 GameModeExplore::~GameModeExplore.
// The game exports a distinct, out-of-line wide-string ABI. Do not bind
// that class name to the toolchain's basic_string typedef.
#include "Messages/MessageObserver.h"
// In this binary these two slots have IAttribute default implementations.
// Retain the interface signatures and slot order, but bind their '= 0'
// initializers to class constants instead of marking the functions pure.
#define HasMember(id) HasMember(id); static const bool HasMemberIsPure
#define GetMemberId(name) GetMemberId(name); static const bool GetMemberIdIsPure
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// These independently verified headers describe alternative views of the
// receiver/observer interfaces. Keep their overlapping helper names distinct.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"

namespace ECBase {
template<class K> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
class TokenManager {
public:
    int unk0;
    void* tokenAttr;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}
class GameMode : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};
class GameModeExplore : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeExplore();
};

typedef ECBase::ECString ExploreName;
struct AttrVtbl {
    void* s0;
    void* s1;
    void* s2;
    void* s3;
    void (__thiscall* RemoveMember)(void* self, unsigned int key);
    void* s5;
    unsigned int (__thiscall* GetMemberId)(void* self, void* name);
};
// Members and token objects removed by name: the name is the caller's temporary.
static __forceinline void RemoveNamedMember(void* attr, const ExploreName& name)
{
    AttrVtbl* v = *(AttrVtbl**)attr;
    v->RemoveMember(attr, v->GetMemberId(attr, (void*)&name));
}
static __forceinline void ClearToken(const ExploreName& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(((SmartData::IAttribute*)&tm->tokenAttr)->GetMemberId((void*)&name));
}

// FUNCTION: 0x0070B280
GameModeExplore::~GameModeExplore()
{
    RemoveNamedMember((char*)this + 0x1c, L"GUITargetedPlayer");
    RemoveNamedMember((char*)this + 0x1c, L"InTargetingMode");
    RemoveNamedMember((char*)this + 0x1c, L"TargetRadius");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosX");
    RemoveNamedMember((char*)this + 0x1c, L"CrossHairPosY");
    RemoveNamedMember((char*)this + 0x1c, L"PendingTargetID");
    ClearToken(L"GameModeExplore");
}
