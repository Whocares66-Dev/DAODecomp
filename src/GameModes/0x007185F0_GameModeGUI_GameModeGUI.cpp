// Candidate for 0x007185F0 GameModeGUI::~GameModeGUI.

// The standalone headers supply different declarations of the observer bases.
// MessageObserver uses the base definitions in its own header.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"
// Both defaults are defined in src/Data/IAttribute.cpp and inherited by this table.
// Capture the header's pure specifiers on constants to retain its signatures and slots.
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
#include <string>

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// The original stack frame holds an aligned string without a separate buffer cookie.
struct StringStorage { unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)]; };
inline void* operator new(size_t, StringStorage& storage) throw() { return &storage; }
class LocalName {
    StringStorage storage;
public:
    __forceinline LocalName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline ~LocalName() { value().~basic_string(); }
};

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
class NamedMemberLookup {}; class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};

template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

class TokenSub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned int GetHash(std::wstring* name);
};

class TokenManager {
public:
    char pad0[4];
    TokenSub sub;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

class GUISystem {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// Stand-in for SmartData::Attribute<bool>: 0x10 bytes.
class SceneAttr {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(bool value);
    int pad[3];
    ~SceneAttr();
};

class GameModeGUI : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad0[0x5c / 4];
    SceneAttr closeSceneCompletely;
    virtual ~GameModeGUI();
};

// FUNCTION: 0x007185F0
GameModeGUI::~GameModeGUI()
{
    g_clientExoApp->guiSystem->vf16();
    LocalName name(L"SaveLoad");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->sub.GetHash(&name.value());
    tm->ClearObject(h);
}
