// Candidate for 0x0070B280 GameModeExplore::~GameModeExplore. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
    virtual void AddMember();
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName();
    virtual unsigned int GetMemberId(void* name);
};

template<class A, class B, class C, class D>
class Attribute : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember();
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName();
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
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

class GameModeExplore : public GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeExplore();
};

struct AttrVtbl {
    void* s0;
    void* s1;
    void* s2;
    void* s3;
    void (__thiscall* RemoveMember)(void* self, unsigned int key);
    void* s5;
    unsigned int (__thiscall* GetMemberId)(void* self, void* name);
};

// FUNCTION: 0x0070B280
GameModeExplore::~GameModeExplore()
{
    {
        std::wstring name(L"GUITargetedPlayer");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"InTargetingMode");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"TargetRadius");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"CrossHairPosX");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"CrossHairPosY");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"PendingTargetID");
        void* attr = (char*)this + 0x1c;
        AttrVtbl* v = *(AttrVtbl**)attr;
        unsigned int key = v->GetMemberId(attr, &name);
        v->RemoveMember(attr, key);
    }
    {
        std::wstring name(L"GameModeExplore");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = tm->tokenAttr.GetMemberId(&name);
        tm->ClearObject(h);
    }
}



