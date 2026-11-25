// Candidate for 0x006EC420 PlotGroup::PlotGroup.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class K, class V, class P> class ECHashMap {};
template<class K> class ECHashParams {};
}

class TlkString {
public:
    int pad[13];
};

namespace SmartData {

class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class O>
class Attribute {
public:
    char pad0[0x28];
    Attribute(const T& v);
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<TlkString, L, S, O> {
public:
    char pad0[0x34];
    Attribute(const TlkString& v);
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<bool, L, S, O> {
public:
    char pad0[0x10];
    Attribute(const bool& v) throw();
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<unsigned short, L, S, O> {
public:
    char pad0[0x10];
    Attribute(const unsigned short& v) throw();
    ~Attribute();
};
template<class L, class S, class O>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, L, S, O> : public IAttribute, public Messages::Observable {
public:
    void* FindMember(unsigned int);
    virtual int IAttribute::HasMember(unsigned int id);
    virtual unsigned int IAttribute::GetMemberId(void* name);
    void AddMember(unsigned int key, void* value);
    void RemoveMember(unsigned int);
    unsigned char SetMemberName(void* name, unsigned int key);
    void* GetMemberName(unsigned int);
    void vf20(); void NotifyObservers(); void SetFromText(void*); void* GetTextInto(void*); void* GetText(void*); double GetNumber(); int* GetTypeTag(); bool SetFromAttribute(void*);
    void* CreateMemberIterator();
    char pad0[0x30];
};
}


namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class PlotGroup : public SmartData::SmartObject {
public:
    PlotGroup(void* resRefIn, void* nameIn);
    virtual ~PlotGroup();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resRef;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCurrentQuests;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> expandedInCompletedQuests;
    SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> priority;
};

// Keep the real string in aligned storage: a direct ECString local makes VC8
// add a second /GS cookie and copy parameters, unlike the original function.
// Construction, access and destruction all use the real ECString API.
class PlotMemberName {
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
    PlotMemberName(const PlotMemberName&);
    PlotMemberName& operator=(const PlotMemberName&);
public:
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline PlotMemberName(const wchar_t* text) { get().ECBase::ECString::ECString(text); }
    __forceinline ~PlotMemberName() { get().~ECString(); }
};

// FUNCTION: 0x006EC420
PlotGroup::PlotGroup(void* resRefIn, void* nameIn)
    : resRef(*(const ECBase::ECString*)resRefIn),
      name(*(const TlkString*)nameIn),
      expandedInCurrentQuests((*(bool*)&resRefIn = true, *(bool*)&resRefIn)),
      expandedInCompletedQuests((*(bool*)&resRefIn = true, *(bool*)&resRefIn)),
      priority((resRefIn = (void*)0xffff, *(unsigned short*)&resRefIn))
{
    {
        PlotMemberName temporary(L"ResRef");
        ECBase::ECString& s = temporary.get();
        unsigned int& key = *(unsigned int*)&resRefIn;
        // Crc32Wide has a legacy void* declaration; it only reads the text.
        key = Crc32Wide(const_cast<wchar_t*>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &resRef);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"Name");
        ECBase::ECString& s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &name);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"ExpandedInCurrentQuests");
        ECBase::ECString& s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &expandedInCurrentQuests);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"ExpandedInCompletedQuests");
        ECBase::ECString& s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &expandedInCompletedQuests);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"Priority");
        ECBase::ECString& s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t*>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->AddMember(key, &priority);
        static_cast<SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*>(this)->SetMemberName(&s, key);
    }
}
