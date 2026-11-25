#include "ECBase/ECString.h"
#include <vector>
#include <hash_map>
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

// The executable uses this out-of-line string ABI.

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
    template<class T> void RegisterText(const ECBase::ECString& name);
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
    int field0xC0;
};
}

// Each message class registers under its name: the name is the caller's temporary.
template<class T> static __forceinline void RegisterMessageText(const ECBase::ECString& name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

// FUNCTION: 0x007FD930
GUI::GUICharGenBase::GUICharGenBase(void* name, int b)
    : GUIScene(name, name, 3, b, 0)
{
    field0xC0 = -1;
    RegisterMessageText<CharGenStartMessage>(L"CharGenStartMessage");
    RegisterMessageText<ResetMessage>(L"ResetMessage");
    RegisterMessageText<CharGenEndMessage>(L"CharGenEndMessage");
    RegisterMessageText<CharGenAssignAttributeMessage>(L"CharGenAssignAttributeMessage");
    RegisterMessageText<CharGenAssignAbilityMessage>(L"CharGenAssignAbilityMessage");
    RegisterMessageText<AutoLevelUpMessage>(L"AutoLevelUpMessage");
    RegisterMessageText<LoadSeededCharactersMessage>(L"LoadSeededCharactersMessage");
    RegisterMessageText<UpdatePaperDollFromSeededCharacterMessage>(L"UpdatePaperDollFromSeededCharacterMessage");
}



