#include "ECBase/ECString.h"
#include <vector>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "SmartData/ObserverNotification.h"

namespace ECBase {
class ECString;
template <class K, class V, class P> class ECHashMap;
template <class K> class ECHashParams;
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

class NamedMemberLookup {};

class __declspec(novtable) IAttribute {
public:
    virtual void FindMember();
    virtual void Slot1();
    virtual void HasMember(void* name);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(const ECBase::ECString& value);
    ~Attribute();
};

template <>
class __declspec(novtable) Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute {
public:
    Attribute() {}
    virtual void FindMember();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember();
    virtual void SetMemberName(void* name, unsigned int key);
};

class TokenSlot {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* name, unsigned int key);
};

class TokenManager {
public:
    int pad0;
    TokenSlot slot4;
    void SetObject(unsigned int key, void* obj);
    static TokenManager* Get();
};
}

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer {
public:
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
    virtual Messages::MessageReceiver* Clone();
    virtual int RegisterClass();
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~GUIScene();
};

class __declspec(novtable) BaseAt20 {
public:
    virtual void Tock();
};

class GUICustomLoading : public GUIScene,
                         public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>,
                         public BaseAt20 {
public:
    GUICustomLoading();
    virtual ~GUICustomLoading();
    int pad24[39];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICustomLoading_data;
};

// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
template<class O> static __forceinline void RegisterTokenObject(const ECBase::ECString& name, O* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(key, object);
    tm->slot4.Slot5((ECBase::ECString*)&name, key);
}
template<class A> static __forceinline void RegisterNamedMember(A* b, const ECBase::ECString& name, void* attr)
{
    unsigned int key = Crc32Wide((void*)name.c_str(), name.size());
    b->AddMember(key, attr);
    b->SetMemberName((ECBase::ECString*)&name, key);
}

// FUNCTION: 0x00728BC0
GUICustomLoading::GUICustomLoading()
    : GUIScene(L"CustomLoading", L"load_custom", 8, 1, 0x10),
      GUICustomLoading_data(ECBase::ECString())
{
    RegisterTokenObject(L"GUICustomLoading", this);
    RegisterNamedMember((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this, L"LoadingImage", &GUICustomLoading_data);
}
}
