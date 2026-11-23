#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad0;
    wchar_t* ptr4;
    int pad8[3];
    int length14;
    unsigned int capacity18;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString;
template <class K, class V, class P> class ECHashMap;
template <class K> class ECHashParams;
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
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
    Attribute(const std::wstring& value);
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
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void* Clone();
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

// FUNCTION: 0x00728BC0
GUICustomLoading::GUICustomLoading()
    : GUIScene(L"CustomLoading", L"load_custom", 8, 1, 0x10),
      GUICustomLoading_data(std::wstring())
{
    {
        std::wstring name(L"GUICustomLoading");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int key = Crc32Wide(name.capacity18 >= 8 ? (void*)name.ptr4 : (void*)&name.ptr4, name.length14);
        tm->SetObject(key, this);
        tm->slot4.Slot5(&name, key);
    }
    {
        std::wstring name(L"LoadingImage");
        unsigned int key = Crc32Wide(name.capacity18 >= 8 ? (void*)name.ptr4 : (void*)&name.ptr4, name.length14);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->AddMember(key, &GUICustomLoading_data);
        ((SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->SetMemberName(&name, key);
    }
}
}
