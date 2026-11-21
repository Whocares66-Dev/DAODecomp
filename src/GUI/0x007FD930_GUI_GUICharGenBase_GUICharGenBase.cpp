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

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* observer);
};
}
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    virtual void* GetClassInfo();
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
    virtual void* GetClassInfo();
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



