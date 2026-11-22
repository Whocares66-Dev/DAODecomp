// The recovered headers carry incompatible embedded dependency declarations.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"
// These two slots have inherited out-of-line implementations in this build.
// Consume the recovered pure specifiers without adding instance storage.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

// This specialization is supplied out of line by the executable.
namespace std {
template<> vector<int>::~vector();
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute : public IAttribute {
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
    virtual ~Attribute();
};
class AttrBase20 {
public:
    virtual ~AttrBase20();
    int pad[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase20 {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace ECMemory {
void operator_delete(void* p);
}

#include <map>
namespace std {
template<> void map<int, int>::clear();
}

struct TreeBlock {
    std::map<int, int> tree;
    unsigned int unk80;
    unsigned int unk84;
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~FilteredGroupedItemView();

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<int> unk60;
    unsigned int unk70;
    std::map<int, int> unk74;
    unsigned int unk80;
    unsigned int unk84;
};

// FUNCTION: 0x007FB4B0
FilteredGroupedItemView::~FilteredGroupedItemView()
{
    unk74.clear();
}











