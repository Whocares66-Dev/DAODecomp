#include "ECBase/ECString.h"
#include <vector>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad4;
};



class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace ECBase {
template<class K> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

class IAttribute {
public:
    virtual void FindMember();
    virtual void vf4();
    virtual bool HasMember(void* name);
    virtual void AddMember(void* a, void* b);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void* a, void* b);
    virtual unsigned int GetMemberId(void* name);
};

template<class M, class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(void* a, void* b);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(void* a, void* b);
};

class Attr2 {
public:
    virtual ~Attr2();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Attr2 {
public:
    virtual ~SmartObject();
};

class TokenData {
public:
    virtual void FindMember();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int Lookup(void* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenData data;
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual ~GameMode();
};

class GameModeExplore : public GameMode {
public:
    virtual ~GameModeExplore();
};

class GameModeCombat : public GameModeExplore {
public:
    virtual ~GameModeCombat();
};

// Members and token objects removed by name: the name is the caller's temporary.
static __forceinline void RemoveNamedMember(SmartData::IAttribute* attr, const ECBase::ECString& name)
{
    attr->RemoveMember(attr->GetMemberId((void*)&name));
}
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->data.Lookup((void*)&name));
}

// FUNCTION: 0x0076E6D0
GameModeCombat::~GameModeCombat()
{
    RemoveNamedMember(this, L"InCombatMode");
    ClearToken(L"GameModeCombat");
}


