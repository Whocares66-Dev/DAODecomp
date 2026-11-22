#pragma inline_depth(0)
#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
// MessageObserver.h supplies the receiver used by its inheritance chain.
// Keep the standalone header's incompatible receiver declaration separate.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// The lookup attribute inherits the concrete implementations of these slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
// Preserve the original out-of-line string calls and exception cleanup states.
#define __forceinline __declspec(noinline)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
#undef GetClassInfo
#undef RegisterClass

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct NamedMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification() {} int pad[13]; };
template <class T, class L, class S, class N> class Attribute;
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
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
class TournamentScoreboardEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field80;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field90;
public:
    TournamentScoreboardEntry();
    virtual ~TournamentScoreboardEntry();
};
}

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry()
    : field58(std::wstring()), field80(false), field90(false)
{
    SmartData::SmartAttribute* attr = this;
    {
        std::wstring name(L"Name");
        void* data = name.heap;
        if (name._Myres < 8) data = &name.buffer;
        unsigned int key = Crc32Wide(data, name._Mysize);
        attr->AddMember(key, &field58);
        attr->SetMemberName(&name, key);
    }
    {
        std::wstring winner(L"Defeated");
        void* data = winner.heap;
        if (winner._Myres < 8) data = &winner.buffer;
        unsigned int key = Crc32Wide(data, winner._Mysize);
        attr->AddMember(key, &field80);
        attr->SetMemberName(&winner, key);
    }
    {
        std::wstring isPlayer(L"IsPlayer");
        void* data = isPlayer.heap;
        if (isPlayer._Myres < 8) data = &isPlayer.buffer;
        unsigned int key = Crc32Wide(data, isPlayer._Mysize);
        attr->AddMember(key, &field90);
        attr->SetMemberName(&isPlayer, key);
    }
}

