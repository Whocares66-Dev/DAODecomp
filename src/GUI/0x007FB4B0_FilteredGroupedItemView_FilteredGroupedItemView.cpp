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
class AttrBase1C {
public:
    virtual ~AttrBase1C();
};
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

namespace ECMemory {
void operator_delete(void* p);
}

namespace std {
template <class T>
class vector {
public:
    ~vector();
    int pad[4];
};
struct _TreeIter {
    void* tree;
    void* node;
    _TreeIter(void* t, void* n) : tree(t), node(n) {}
};
class _TreeRoot {
public:
    ~_TreeRoot() {}
};
class _TreeBase : public _TreeRoot {
public:
    int* EraseRange(int* out, _TreeIter first, _TreeIter last);
    __forceinline ~_TreeBase() {
        int tmp[2];
        EraseRange(tmp, _TreeIter(this, head->left), _TreeIter(this, head));
        Node* h = head;
        ECMemory::operator_delete(h);
        head = 0;
        size = 0;
    }
    int unk0;
    struct Node { void* left; };
    Node* head;
    unsigned int size;
};
class map : public _TreeBase {
public:
    void clear();
};
}

struct TreeBlock {
    std::map tree;
    unsigned int unk80;
    unsigned int unk84;
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~FilteredGroupedItemView();

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<int> unk60;
    unsigned int unk70;
    std::map unk74;
    unsigned int unk80;
    unsigned int unk84;
};

// FUNCTION: 0x007FB4B0
FilteredGroupedItemView::~FilteredGroupedItemView()
{
    unk74.clear();
}
