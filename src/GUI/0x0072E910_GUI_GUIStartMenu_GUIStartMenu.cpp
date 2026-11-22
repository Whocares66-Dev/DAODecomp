// The standalone receiver header and the observer header publish distinct
// receiver declarations. Keep the standalone variant outside the active hierarchy.
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include <windows.h>
#include <xstring>
// Use the out-of-line string destructor so MSVC emits the original unwind states.
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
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
    Attribute(const std::wstring& value);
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
    virtual void Register(std::wstring* name, unsigned int id);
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
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int mask, unsigned int flags);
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
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIStartMenu();
    virtual void Close();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}

#pragma inline_depth(0)
// FUNCTION: 0x0072E910
GUI::GUIStartMenu::GUIStartMenu()
    : GUIScene(L"StartMenu", L"startmenu2", 3, 0, 0), data(std::wstring())
{
    std::wstring name(L"GUIStartMenu");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int id = Crc32Wide(name._Myres >= 8 ? *(void**)name.buffer : (void*)name.buffer, name._Mysize);
    tm->SetObject(id, this);
    tm->reg.Register(&name, id);
}

