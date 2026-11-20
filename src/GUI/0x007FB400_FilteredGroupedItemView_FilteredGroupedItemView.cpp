namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace std {
template <class T>
class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
