// MessageObserver supplies its own receiver and observer base declarations.
// Isolate the older standalone declarations from those canonical bases.
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// Use word storage to preserve the original stack frame for the STL string.
struct StringStorage { unsigned words[sizeof(std::wstring) / sizeof(unsigned)]; };
inline void* operator new(size_t, StringStorage& storage) throw() { return &storage; }
class LocalName {
    StringStorage storage;
public:
    __forceinline LocalName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline ~LocalName() { value().~basic_string(); }
};

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class Map, class Lookup, class Storage, class Notify> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
class AttrB { public: virtual ~AttrB(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
class TokenStore {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(std::wstring* key, unsigned crc);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned key, void* obj);
    int unk0;
    TokenStore store;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned b, unsigned flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
}

class ConfirmPurchaseMessage;
class CancelPurchaseMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class GUIPurchaseConfirm : public GUI::GUIScene {
public:
    GUIPurchaseConfirm();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIPurchaseConfirm();
    virtual void OnShow();
    int pad[(0xc0 - sizeof(GUIScene)) / 4];
};
}

// FUNCTION: 0x00724E60
GUI::GUIPurchaseConfirm::GUIPurchaseConfirm()
    : GUIScene(L"PurchaseConfirm", L"PurchaseConfirm", 6, 0, 0x20)
{
    {
        LocalName localKey(L"PurchaseConfirm");
        std::wstring& key = localKey.value();
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        void* data = (void*)key.c_str();
        unsigned crc = Crc32Wide(data, key.size());
        tm->SetObject(crc, this);
        tm->store.Register(&key, crc);
    }
    MessageFactoryRegistry::Get()->RegisterText<ConfirmPurchaseMessage>(L"ConfirmPurchaseMessage");
    MessageFactoryRegistry::Get()->RegisterText<CancelPurchaseMessage>(L"CancelPurchaseMessage");
}


