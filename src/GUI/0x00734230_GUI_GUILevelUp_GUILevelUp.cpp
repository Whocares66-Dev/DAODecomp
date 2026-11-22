// MessageObserver.h supplies its own incompatible MessageReceiver declaration.
// Keep the standalone header isolated from that complete hierarchy.
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include <string>

template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::~basic_string();

// Word-aligned storage keeps the original caller's stack protection scheme.
class WideStringStorage {
    int words[sizeof(std::wstring) / sizeof(int)];
public:
    __forceinline WideStringStorage(const wchar_t* text) {
        get().std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~WideStringStorage() { get().std::basic_string<wchar_t>::~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(words); }
    __forceinline operator const std::wstring&() { return get(); }
};

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class TokenRegistrar {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void Register(const std::wstring& name, unsigned id);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned id, void* obj);
    int unk0;
    TokenRegistrar sub;
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
template<class Map, class Lookup, class Storage, class Notify> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUICharGenBase : public GUI::GUIScene {
public:
    GUICharGenBase(const std::wstring& name, int kind);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
};

class GUILevelUp : public GUI::GUICharGenBase {
public:
    GUILevelUp();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp();
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

class CharGenSelectLevelupClassMessage;

// FUNCTION: 0x00734230
GUI::GUILevelUp::GUILevelUp()
    : GUICharGenBase(WideStringStorage(L"LevelUp"), 8)
{
    SmartData::TokenManager* tm;
    {
        WideStringStorage b(L"GUILevelUp");
        tm = SmartData::TokenManager::Get();
        void* p = const_cast<wchar_t*>(b.get().c_str());
        unsigned crc = Crc32Wide(p, b.get().size());
        tm->SetObject(crc, this);
        tm->sub.Register(b, crc);
    }
    {
        WideStringStorage c(L"CharGenSelectLevelupClassMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectLevelupClassMessage>(c);
    }
}
