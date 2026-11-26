#include "Messages/MessageReceiver.h"
#include <windows.h>
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// This vtable inherits the two default lookup implementations from IAttribute.
// Keep their header signatures and consume the pure specifiers on these slots.
#define HasMember(args) HasMember(args); static const int hasMemberDefault
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const ECBase::ECString& value);
    Attribute(const Attribute& other);
    ~Attribute();
};

class TokenRegistrar {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(ECBase::ECString* name, unsigned int id);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int id, void* obj);
    int unk0;
    TokenRegistrar reg;
};
}

namespace SmartData {
class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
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
};
class HashBase {
public:
    virtual ~HashBase();
    int unk4;
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public HashBase {
public:
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int mask, unsigned int flags);
    GUIScene(const GUIScene& other);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x28) / 4];
};

class GUIStartMenu : public GUIScene {
public:
    GUIStartMenu();
    GUIStartMenu(const GUIStartMenu& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIStartMenu();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

// Same empty constructor as Core/ECString.cpp; expose its body to the scoped
// storage constructor below so its out-of-line entry folds to the engine's.
__forceinline ECBase::ECString::ECString() {}

// Own actual ECStrings without exposing their basic_string storage. Word-aligned
// placement storage keeps VC8's original EH-only cookie and local ordering.
class ScopedString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    // Keep the constructor result in eax for the Attribute initializer.
    __declspec(noinline) ScopedString() { value().ECBase::ECString::ECString(); }
    __forceinline ScopedString(const wchar_t* text) { value().ECBase::ECString::ECString(text); }
    __forceinline ~ScopedString() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline operator const ECBase::ECString&() { return value(); }
private:
    ScopedString(const ScopedString&);
    ScopedString& operator=(const ScopedString&);
};

// FUNCTION: 0x0072E910
GUI::GUIStartMenu::GUIStartMenu()
    : GUIScene(ScopedString(L"StartMenu"), ScopedString(L"startmenu2"), 3, 0, 0), data(ScopedString())
{
    ScopedString name(L"GUIStartMenu");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int id = Crc32Wide(const_cast<wchar_t*>(name.value().c_str()), name.value().size());
    tm->SetObject(id, this);
    tm->reg.Register(&name.value(), id);
}

