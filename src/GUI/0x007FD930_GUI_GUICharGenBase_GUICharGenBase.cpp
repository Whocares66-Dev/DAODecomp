#define std HeaderStd
#include <vector>
#include <hash_map>
#undef std
#include "Messages/MessageReceiver.h"

// These independently verified headers contain incompatible companion views.
namespace MessageObserverHeader {
namespace std = ::HeaderStd;
#include "Messages/MessageObserver.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ObservableHeader {
#include "Messages/Observable.h"
}
#include "SmartData/IAttribute.h"

namespace Messages {
using MessageObserverHeader::Messages::MessageObserver;
using MessageObserverHeader::Messages::ClassInfo;
using ObserverHeader::Messages::Observer;
using ObservableHeader::Messages::Observable;
}

// The executable uses this out-of-line string ABI.
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CharGenStartMessage;
class ResetMessage;
class CharGenEndMessage;
class CharGenAssignAttributeMessage;
class CharGenAssignAbilityMessage;
class AutoLevelUpMessage;
class LoadSeededCharactersMessage;
class UpdatePaperDollFromSeededCharacterMessage;

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
// Supply the two inherited defaults made pure by the published interface.
namespace AttributeDefaults {
class IAttribute : public SmartData::IAttribute {
public:
    virtual int HasMember(unsigned int id);
    virtual unsigned int GetMemberId(void* name);
};
}
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute : public AttributeDefaults::IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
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
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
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
    GUIScene(void* name, void* filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void OnNotify(void* attribute);
    char pad0[0xC0 - sizeof(SmartData::SmartObject)];
};

class GUICharGenBase : public GUI::GUIScene {
public:
    GUICharGenBase(void* name, int b);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int field0xC0;
};
}

// FUNCTION: 0x007FD930
GUI::GUICharGenBase::GUICharGenBase(void* name, int b)
    : GUIScene(name, name, 3, b, 0)
{
    field0xC0 = -1;
    {
        std::wstring s(L"CharGenStartMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenStartMessage>(s);
    }
    {
        std::wstring s(L"ResetMessage");
        MessageFactoryRegistry::Get()->RegisterText<ResetMessage>(s);
    }
    {
        std::wstring s(L"CharGenEndMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenEndMessage>(s);
    }
    {
        std::wstring s(L"CharGenAssignAttributeMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenAssignAttributeMessage>(s);
    }
    {
        std::wstring s(L"CharGenAssignAbilityMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenAssignAbilityMessage>(s);
    }
    {
        std::wstring s(L"AutoLevelUpMessage");
        MessageFactoryRegistry::Get()->RegisterText<AutoLevelUpMessage>(s);
    }
    {
        std::wstring s(L"LoadSeededCharactersMessage");
        MessageFactoryRegistry::Get()->RegisterText<LoadSeededCharactersMessage>(s);
    }
    {
        std::wstring s(L"UpdatePaperDollFromSeededCharacterMessage");
        MessageFactoryRegistry::Get()->RegisterText<UpdatePaperDollFromSeededCharacterMessage>(s);
    }
}



