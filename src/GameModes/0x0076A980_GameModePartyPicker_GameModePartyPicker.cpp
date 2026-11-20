// Candidate for 0x0076A980 GameModePartyPicker::~GameModePartyPicker. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> class vector<void*> {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
class TokenSub {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual unsigned int HashName(std::wstring* name);
};

class TokenManager {
public:
    int pad0;
    TokenSub sub;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};

template<class A, class B, class C, class D> class Attribute;
template<class A, int N> class AttributeStorage { public: char pad[N]; ~AttributeStorage(); };
template<> class Attribute<int, int, int, int> { public: char pad[0x1c]; ~Attribute(); };
template<> class Attribute<int, char, int, int> { public: char pad[0x28]; ~Attribute(); };
template<> class Attribute<char, int, int, int> { public: char pad[0x1c]; ~Attribute(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual void FindMember(); virtual ~Attribute(); };
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}



class AttrThird {
public:
    virtual ~AttrThird();
};

class GameMode : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public AttrThird {
public:
    char pad[0x84 - 0x24];
    virtual ~GameMode();
};

class GameModePartyPicker : public GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    char pad0[0x88 - 0x84];
    std::vector<int> v88;
    char pad1[0x5c - 0x10];
    std::vector<void*> v0e4;
    std::vector<void*> v0f4;
    std::vector<void*> v104;
    std::vector<void*> v114;
    SmartData::Attribute<int, int, int, int> selectedPartyMember;
    SmartData::Attribute<int, char, int, int> mouseOverName;
    SmartData::Attribute<int, char, int, int> mouseOverDescription;
    SmartData::Attribute<char, int, int, int> lockedPartyMembers;
    virtual ~GameModePartyPicker();
};

// FUNCTION: 0x0076A980
GameModePartyPicker::~GameModePartyPicker()
{
    std::wstring name(L"PartyPicker");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->sub.HashName(&name);
    tm->ClearObject(h);
}
