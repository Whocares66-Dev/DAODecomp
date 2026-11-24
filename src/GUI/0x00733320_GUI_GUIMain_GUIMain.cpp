#include "ECBase/ECString.h"

unsigned int Crc32Wide(void* data, int length);

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(float* value);
    ~Attribute();
};
class IAttribute {
public:
    virtual void FindMember();
    virtual void Slot1();
    virtual void HasMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void GetMemberId();
    virtual void GetMemberName();
    virtual ~IAttribute();
};
struct NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void GetMemberName();
    virtual ~Attribute();
};
class TokenStore {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Lookup(void* name, unsigned int key);
};
class TokenManager {
public:
    int unk0;
    TokenStore tokenData;
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
};
}

namespace Messages {
class Observable {
public:
    virtual void GetOwner2();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* message);
    virtual ~Observable();
};
class MessageReceiver {
public:
    virtual void GetClassInfo();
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
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace GUI {
class GUIScene : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Messages::Observable {
public:
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void OnNotify(void* message);
    virtual ~GUIScene();
    int pad[(0xC0 - 0x24) / 4];
};

class GUIMain : public GUIScene {
public:
    GUIMain();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIMain();
    virtual void OnShow();
    virtual void Close();
    static float s_defaultMinimapDistance;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIMain_data;
};
}

// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
template<class O> static __forceinline void RegisterTokenObject(const ECBase::ECString& name, O* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(key, object);
    tm->tokenData.Lookup((void*)&name, key);
}
template<class A> static __forceinline void RegisterNamedMember(A* b, const ECBase::ECString& name, void* attr)
{
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    b->AddMember(key, attr);
    b->SetMemberName((void*)&name, key);
}

// FUNCTION: 0x00733320
GUI::GUIMain::GUIMain()
    : GUIScene(L"Main", L"MainUI", 1, 0, 0),
      GUIMain_data(&s_defaultMinimapDistance)
{
    RegisterTokenObject(L"GUIMain", this);
    RegisterNamedMember((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this, L"MinimapDistance", &GUIMain_data);
}
