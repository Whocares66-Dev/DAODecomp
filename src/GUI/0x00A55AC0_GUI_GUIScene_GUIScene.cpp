// Candidate for 0x00A55AC0 GUI::GUIScene::GUIScene (the 5-argument constructor).

// Isolate the independently recovered observer dependencies.
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#include "Messages/MessageReceiver.h"
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
// These two base slots have out-of-line defaults in this binary.  Keep
// their header signatures and vtable positions, without making them pure.
#define HasMember(id) HasMember(id); static const int HasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int GetMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline
#undef RegisterClass
#undef GetClassInfo
#pragma inline_depth(0)
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
class IAttribute;
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    Attribute(const Attribute& other);
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad0;
    void* observableVftable;
    int pad[2];
    Attribute(const bool& value) throw();
    ~Attribute();
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
};
class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
public:
    SmartObject();
    SmartObject(const SmartObject& other);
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
    void* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};
}

unsigned int Crc32Wide(void* data, int length);
__forceinline const bool& false_value(void*& p) { *(bool*)&p = false; return *(bool*)&p; }

// FUNCTION: 0x00A55AC0
GUI::GUIScene::GUIScene(void* name, void* filename, int layer, unsigned int b, unsigned int flags)
    : name(*(const std::wstring*)name), filename(*(const SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)filename),
      layer(layer), behaviourMask(b), movieFlags(flags), cached(false_value(name))
{
    SmartData::IAttribute* h = this;
    system = 0;
    shown = false;
    hiddenKept = false;
    field_0xBE = 0;
    field_0xBF = 0;
    {
        std::wstring key(L"Filename");
        void* data = key.heap;
        if (key._Myres < 8) data = key.buffer;
        name = (void*)Crc32Wide(data, key._Mysize);
        h->AddMember((unsigned int)name, &this->filename);
        h->SetMemberName(&key, (unsigned int)name);
    }
    {
        std::wstring key(L"Cached");
        void* data = key.heap;
        if (key._Myres < 8) data = key.buffer;
        name = (void*)Crc32Wide(data, key._Mysize);
        h->AddMember((unsigned int)name, &cached);
        h->SetMemberName(&key, (unsigned int)name);
    }
    ((Messages::Observer*)(Messages::MessageObserverObserver*)this)->Observe(&cached ? &cached.observableVftable : 0);
}
