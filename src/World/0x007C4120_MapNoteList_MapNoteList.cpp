// Candidate for 0x007C4120 MapNoteList::~MapNoteList.

#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Private/ObserverArray.h"

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};

}

namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
    ~Attribute();
};
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class BaseAt20 {
public:
    virtual ~BaseAt20();
    char pad[0x38 - 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public BaseAt20 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
};

// FUNCTION: 0x007C4120
MapNoteList::~MapNoteList()
{
    mapNotes.GetAddress_0xC()->Clear(0);
    mapNotes.unk24();
}

