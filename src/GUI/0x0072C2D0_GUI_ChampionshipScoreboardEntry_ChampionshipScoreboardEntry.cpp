#include <windows.h>
#undef GetClassInfo
#undef RegisterClass

// These standalone headers describe alternate declarations of the message bases.
// Keep them separate from the complete MessageObserver hierarchy.
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
#define throw(...)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#undef __forceinline
#undef throw
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification() {} int pad[13]; };

// The map attribute uses the concrete defaults for these two interface slots.
// This adapter adds no fields and keeps the IAttribute subobject at offset zero.
namespace Defaults {
class IAttribute : public SmartData::IAttribute {
public:
    virtual int HasMember(unsigned int id);
    virtual unsigned int GetMemberId(void* name);
};
}
template <class T, class L, class S, class N> class Attribute;
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public Defaults::IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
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
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject() {}
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad[(sizeof(T) == 1) ? 4 : 10];
    template <class V> Attribute(const V& value);
    ~Attribute();
};
template <> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[4];
    Attribute(const bool& value) throw();
    ~Attribute();
};
}

namespace GUI {
class ChampionshipScoreboardEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field80;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field90;
public:
    ChampionshipScoreboardEntry();
    virtual ~ChampionshipScoreboardEntry();
};
}

#pragma inline_depth(0)
// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : field58(std::wstring()), field80(false), field90(false)
{
    SmartData::SmartAttribute* attr = this;
    {
        std::wstring name(L"Name");
        void* data = name.heap;
        if (name._Myres < 8) data = &name.heap;
        unsigned int key = Crc32Wide(data, name._Mysize);
        attr->AddMember(key, &field58);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring winner(L"Winner");
        void* data = winner.heap;
        if (winner._Myres < 8) data = &winner.heap;
        unsigned int key = Crc32Wide(data, winner._Mysize);
        attr->AddMember(key, &field80);
        attr->SetMemberName(&winner, key);
    }
    {
        std::wstring isPlayer(L"IsPlayer");
        void* data = isPlayer.heap;
        if (isPlayer._Myres < 8) data = &isPlayer.heap;
        unsigned int key = Crc32Wide(data, isPlayer._Mysize);
        attr->AddMember(key, &field90);
        attr->SetMemberName(&isPlayer, key);
    }
}
