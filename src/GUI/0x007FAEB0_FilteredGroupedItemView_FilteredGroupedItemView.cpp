namespace Messages
{
class MessageReceiver
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone() = 0;
    virtual void *RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer
{
  public:
    virtual void OnNotify(void *message) = 0;
    virtual void OnNotifierDestroyed(void *attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void *message);
};
} // namespace Messages

namespace ECBase
{
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace SmartData
{
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute;
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification>
{
  public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrBase20
{
  public:
    virtual ~AttrBase20();
    int pad[13];
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public AttrBase20
{
  public:
    SmartObject();
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~SmartObject();
};
} // namespace SmartData

struct TreeNode
{
    TreeNode *left;
    TreeNode *parent;
    TreeNode *right;
    unsigned char pad[0x15 - 0x0c];
    unsigned char isNil;
};

namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned int n);
    vector(const vector &other);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int pad[4];
};
class _Tree
{
  public:
    int unk0;
    TreeNode *head;
    unsigned int size;
    unsigned int unk80;
    unsigned int unk84;
    TreeNode *_Buynode();
    void FUN_004DB640(void *out, void *pair);
    _Tree()
    {
        TreeNode *h = _Buynode();
        head = h;
        h->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk84 = 0;
    }
    ~_Tree();
};
} // namespace std

class ItemFilterAll
{
  public:
    ItemFilterAll()
    {
    }
    virtual ~ItemFilterAll()
    {
    }
};
class ItemFilterWeapons
{
  public:
    ItemFilterWeapons()
    {
    }
    virtual ~ItemFilterWeapons()
    {
    }
};
class ItemFilterArmour
{
  public:
    ItemFilterArmour()
    {
    }
    virtual ~ItemFilterArmour()
    {
    }
};
class ItemFilterAccessories
{
  public:
    ItemFilterAccessories()
    {
    }
    virtual ~ItemFilterAccessories()
    {
    }
};
class ItemFilterOther
{
  public:
    ItemFilterOther()
    {
    }
    virtual ~ItemFilterOther()
    {
    }
};
class ItemFilterPlot
{
  public:
    ItemFilterPlot()
    {
    }
    virtual ~ItemFilterPlot()
    {
    }
};
class ItemFilterBuybackSellback
{
  public:
    ItemFilterBuybackSellback()
    {
    }
    virtual ~ItemFilterBuybackSellback()
    {
    }
};
class ItemFilterCrafting
{
  public:
    ItemFilterCrafting()
    {
    }
    virtual ~ItemFilterCrafting()
    {
    }
};

struct FilterInsert
{
    int key;
    void *value;
    void *out;
    int pad[2];
};

class FilteredGroupedItemView : public SmartData::SmartObject
{
  public:
    FilteredGroupedItemView(void *itemSource);
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void *RegisterClass();
    virtual ~FilteredGroupedItemView();

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<int> unk60;
    unsigned int unk70;
    std::_Tree unk74;
};

__forceinline void AddFilter(std::_Tree *t, int key, void *value)
{
    FilterInsert f;
    f.key = key;
    f.value = value;
    t->FUN_004DB640(&f.out, &f);
}

// FUNCTION: 0x007FAEB0
FilteredGroupedItemView::FilteredGroupedItemView(void *itemSource)
    : SmartData::SmartObject(), unk58((unsigned int)itemSource), unk5C(0), unk60(0), unk70(0xffffffff)
{
    std::_Tree *t = &unk74;
    AddFilter(t, 0, new ItemFilterAll());
    AddFilter(t, 1, new ItemFilterWeapons());
    AddFilter(t, 2, new ItemFilterArmour());
    AddFilter(t, 3, new ItemFilterAccessories());
    AddFilter(t, 4, new ItemFilterOther());
    AddFilter(t, 6, new ItemFilterPlot());
    AddFilter(t, 7, new ItemFilterBuybackSellback());
    AddFilter(t, 5, new ItemFilterCrafting());
}
