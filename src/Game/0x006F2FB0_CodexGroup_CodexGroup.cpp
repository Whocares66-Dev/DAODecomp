// These independently verified headers describe overlapping messaging types.
// Keep the standalone variants separate from the combined MessageObserver view.
namespace ObserverHeader {
#include "Messages/Observer.h"
}
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"

struct Stub {
    void* GetAddress_0xC();
};

struct unk_ptr {};

namespace ECBase {
// Retain the verified storage layout and expose the legacy cleanup entry point.
template<class T>
class ECDynArray : public ObserverHeader::ECBase::ECDynArray<T> {
public:
    void DestroyAll(char freeStorage);
};
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}

namespace SmartData {
struct NoMemberLookup { };
struct IndexedPointerMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };
struct TlkString { };
struct NamedMemberLookup { };
class IAttribute;

class AttrBase {
public:
    virtual void FindMember();
};

class AttrSub {
public:
    virtual ~AttrSub();
};

template<class T, class L, class S, class N, int Size>
class Attribute : public AttrBase, public AttrSub {
public:
    virtual void FindMember();
    virtual ~Attribute();
    int pad[(Size - 8) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification, 0x3c> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CodexGroup : public SmartData::SmartObject {
public:
    virtual ~CodexGroup();
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> updated;
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x1c> codexList;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> codexGroup;
};

// FUNCTION: 0x006F2FB0
CodexGroup::~CodexGroup()
{
    ((ECBase::ECDynArray<unk_ptr>*)((Stub*)&codexList)->GetAddress_0xC())->DestroyAll(0);
}
