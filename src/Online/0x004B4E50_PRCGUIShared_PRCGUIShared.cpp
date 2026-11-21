
// best attempt, score 12 (0 = match), Claude Haiku 5.5: score 12 (4 bytes differ, from +0x72). Everything else matches incl. vftable stores, SmartObject ctor call, Crc32Wide arg order (ternary `capacity >= 8 ? ptr : &name`), SetObject/Register virtual slot 5, 10 RegisterText blocks, StaticClassInfo check, flag58. Only diff: the wstring local `name` sits at [esp+0x1c] in the original but [esp+0x18] in mine (original has one extra 4-byte stack slot between the stored `this` at +0x14 and the local). Tried: volatile int in the block / at top (blows the frame to 0x120), reordering. Suspect an extra spilled local declared before `name`. Also aux name notes: PRCGUIShared::RegisterClass (0x4B4E30) and SmartObject::RegisterClass are reported as "RegisterClassA" because of a return-type clash (void vs void*); the skeleton says PRCGUIShared::RegisterClass returns void, but base returns void*, so the override is void* in my stand-in. Frame: pad44 0x30 keeps flag58 at 0x58.
#include <windows.h>
#undef RegisterClass

namespace std {
class wstring {
public:
    int pad1;
    wchar_t* ptr;
    int pad0[3];
    unsigned size;
    unsigned capacity;
    wstring(const wchar_t* s);
    ~wstring();
};
}

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class TokenSub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void Register(std::wstring* name, unsigned hash);
};

class TokenManager {
public:
    int unk0;
    TokenSub inner4;
    static TokenManager* Get();
    void SetObject(unsigned hash, void* obj);
};

class SmartObject;
}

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
    int unk4;
    int unk8;
    int unkC;
    int unk10;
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
class NamedMemberLookup {
public:
    virtual void* FindMember();
    virtual ~NamedMemberLookup();
};

class InternalStorage {
public:
    virtual ~InternalStorage();
};

class IAttribute;
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public L, public S {
public:
    virtual void* FindMember();
    virtual ~Attribute();
    int unk8;
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    SmartObject();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

class PRCGUIShared : public SmartData::SmartObject {
public:
    PRCGUIShared();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    void RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    void RegisterHandler_BuyDownloadMessage();
    void RegisterHandler_InstallContentMessage();
    void RegisterHandler_DisplayInformationDialogMessage();
    void RegisterHandler_RetryDownloadOrInstallMessage();
    void RegisterHandler_OpenTechnicalHelpMessage();
    void RegisterHandler_SetOfferSeenMessage();
    void RegisterHandler_SetAddInSeenMessage();
    void RegisterHandler_UpdateGameMessage();
    char pad44[0x30];
    unsigned char flag58;
};

// FUNCTION: 0x004B4E50
PRCGUIShared::PRCGUIShared()
{
    {
        std::wstring name(L"PRCGUIShared");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide(name.capacity >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.size);
        tm->SetObject(hash, this);
        tm->inner4.Register(&name, hash);
    }
    {
        std::wstring n(L"RefreshBalanceAndEntitlementsMessage");
        MessageFactoryRegistry::Get()->RegisterText<class RefreshBalanceAndEntitlementsMessage>(n);
    }
    {
        std::wstring n(L"BuyDownloadMessage");
        MessageFactoryRegistry::Get()->RegisterText<class BuyDownloadMessage>(n);
    }
    {
        std::wstring n(L"InstallContentMessage");
        MessageFactoryRegistry::Get()->RegisterText<class InstallContentMessage>(n);
    }
    {
        std::wstring n(L"DisplayInformationDialogMessage");
        MessageFactoryRegistry::Get()->RegisterText<class DisplayInformationDialogMessage>(n);
    }
    {
        std::wstring n(L"RetryDownloadOrInstallMessage");
        MessageFactoryRegistry::Get()->RegisterText<class RetryDownloadOrInstallMessage>(n);
    }
    {
        std::wstring n(L"OpenTechnicalHelpMessage");
        MessageFactoryRegistry::Get()->RegisterText<class OpenTechnicalHelpMessage>(n);
    }
    {
        std::wstring n(L"SetOfferSeenMessage");
        MessageFactoryRegistry::Get()->RegisterText<class SetOfferSeenMessage>(n);
    }
    {
        std::wstring n(L"SetAddInSeenMessage");
        MessageFactoryRegistry::Get()->RegisterText<class SetAddInSeenMessage>(n);
    }
    {
        std::wstring n(L"UpdateGameMessage");
        MessageFactoryRegistry::Get()->RegisterText<class UpdateGameMessage>(n);
    }
    if (*(int*)StaticClassInfo() == -1) {
        this->SmartData::SmartObject::RegisterClass();
        this->PRCGUIShared::RegisterMessageHandlers();
    }
    flag58 = 0;
}





