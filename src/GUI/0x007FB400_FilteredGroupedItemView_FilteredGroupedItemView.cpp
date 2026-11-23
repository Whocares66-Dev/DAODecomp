#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace SmartData {
struct IAttribute;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;
}
namespace ECBase {
template <class K, class V, class P> class ECHashMap {};
template <class K> struct ECHashParams {};
}
namespace SmartData {
template <class A, class L, class S, class N>
class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBase1C;
class AttrBase20 {
public:
    virtual ~AttrBase20();
    int pad[13];
};
class SmartObject : public Messages::MessageObserver, public AttrBase1C, public AttrBase20 {
public:
    SmartObject(const SmartObject& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

namespace std {
class _Tree {
public:
    _Tree(const _Tree& other);
    ~_Tree();
    int pad[3];
};
}

struct TreeBlock {
    std::_Tree tree;
    unsigned int unk80;
    unsigned int unk84;
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    FilteredGroupedItemView(const FilteredGroupedItemView& right);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~FilteredGroupedItemView();

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<int> unk60;
    unsigned int unk70;
    TreeBlock unk74;
};

// FUNCTION: 0x007FB400
FilteredGroupedItemView::FilteredGroupedItemView(const FilteredGroupedItemView& right)
    : SmartData::SmartObject(right), unk58(right.unk58), unk5C(right.unk5C), unk60(right.unk60), unk70(right.unk70), unk74(right.unk74)
{
}
