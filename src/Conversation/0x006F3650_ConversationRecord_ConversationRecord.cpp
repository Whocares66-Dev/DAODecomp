#include "Messages/MessageObserver.h"
// This vtable uses the out-of-line IAttribute implementations of these two
// methods. Bind the header's pure specifiers to static constants so the
// declarations retain the header signatures and occupy their original slots.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// The standalone headers supply different declarations of the observer bases.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}

#define vector ObserverVector
#define Observer StandaloneObserver
#define Observable ObservedObject
#include "Messages/Observer.h"
#undef Observable
#undef Observer
#undef vector

#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector
class ConversationLine;
namespace ECBase {
template<> class ECDynArray<ConversationLine*> : public ECDynArray<void*> {
public:
    void DestroyAll(char freeStorage);
};
template<class T> class ECHashParams {};
template<class K,class V,class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup;
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    int pad[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
template<> class Attribute<ECBase::ECDynArray<ConversationLine*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> {
public:
    ~Attribute();
    ECBase::ECDynArray<ConversationLine*>* Get();
    int pad[7];
};
}
class ConversationRecord : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECDynArray<ConversationLine*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> lines;
    virtual ~ConversationRecord();
};
// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord() { lines.Get()->DestroyAll(0); }
