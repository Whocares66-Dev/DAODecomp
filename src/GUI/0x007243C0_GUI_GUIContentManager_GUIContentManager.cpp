#define vector ObserverVector
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef vector
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned length;
    unsigned capacity;
    basic_string(const wchar_t* s);
    basic_string() {}
    ~basic_string();
    wchar_t* data() { return capacity >= 8 ? ptr : buf; }
    unsigned size() const { return length; }
};
}

class AddInEnableMessage;
class AddInDisableMessage;
class AddInDetailsMessage;
class AddInStatusMessage;
class GoToRedeemCodeMessage;
class GUIPRCDialogResultMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

namespace SmartData {
class TokenStore {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(const std::wstring& name, unsigned id);
};

class TokenManager {
public:
    int pad0;
    TokenStore store;
    void SetObject(unsigned id, void* obj);
    static TokenManager* Get();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class M, class L, class S, class N> class Attribute { public: virtual void FindMember(); };
class AttrB {
public:
    virtual void Get();
};
}

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrB {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned b, unsigned flags);
    virtual void OnNotify(void* attribute);
    char pad0[0xA0];
};

class GUIContentManager : public GUI::GUIScene {
public:
    GUIContentManager();
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIContentManager();
};
}

// FUNCTION: 0x007243C0
GUI::GUIContentManager::GUIContentManager()
    : GUIScene(L"PRCContentManager", L"PRCContentManager", 5, 0, 0x20)
{
    volatile GUI::GUIContentManager* spill = this;
    GUI::GUIContentManager* self = this;
    {
        std::wstring name(L"PRCContentManager");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned id = Crc32Wide(const_cast<wchar_t*>(name.data()), name.size());
        tm->SetObject(id, self);
        tm->store.Register(name, id);
    }
    MessageFactoryRegistry::Get()->RegisterText<AddInEnableMessage>(L"AddInEnableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDisableMessage>(L"AddInDisableMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInDetailsMessage>(L"AddInDetailsMessage");
    MessageFactoryRegistry::Get()->RegisterText<AddInStatusMessage>(L"AddInStatusMessage");
    MessageFactoryRegistry::Get()->RegisterText<GoToRedeemCodeMessage>(L"GoToRedeemCodeMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUIPRCDialogResultMessage>(L"GUIPRCDialogResultMessage");
}


