// Candidate for 0x007CA5E0 ListItemLocation::FindLocationFor.

struct Pair64
{
    unsigned int lo;
    unsigned int hi;
};

static __forceinline Pair64 Make(unsigned int lo, unsigned int hi)
{
    Pair64 p;
    p.lo = lo;
    p.hi = hi;
    return p;
}

struct ItemLocationKey
{
    Pair64 a;
    struct Defaults
    {
        unsigned int slot, set, unk10, unk14;
        Defaults()
        {
            unk10 = ~0u;
            unk14 = ~0u;
            set = ~0u;
            slot = 0xff;
        }
    } defaults;

    ItemLocationKey()
    {
    }
    ItemLocationKey(Pair64 p) : a(p)
    {
    }
    ~ItemLocationKey()
    {
    }
};

class CCItem
{
  public:
    bool IsStackable();
    bool CanStack(CCItem *other);
    bool CanMergeWith(CCItem *other);
};

class ItemLocation
{
  public:
    virtual ~ItemLocation();
    virtual void Add(void *a, void *b);
    virtual void *Remove(void *outRecord, void *item, int count);
    virtual void *RemoveByTag(void *outRecord, void *tag, int count);
    virtual void SaveItemList(void *structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void *save_struct, unsigned int field_id);
    virtual void LoadItemList(void *structReader, unsigned int listId);
    virtual void vf1C();
    virtual bool SameKey(int *a, int *b);
    virtual unsigned int GetItemByIndex(unsigned int index);
    virtual void ReAddItem(void *item);
    virtual int GetSortMode();
    virtual bool CanAdd(void *item, void *location);
    virtual bool CanRemove(void *item);
    virtual void AddAt(void *item, void *location);
    virtual void RemoveItem(void *item);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual void *GetItemAt(void *location);
    virtual void *FindItemLocation(void *out, void *item);
    virtual ItemLocationKey FindLocationFor(CCItem *item);
    ItemLocationKey FindItemLocationOrInvalid(CCItem *item);
    unsigned int ownerId;
};

class ListItemLocation : public ItemLocation
{
  public:
    virtual ItemLocationKey FindLocationFor(CCItem *item);
};

// FUNCTION: 0x007CA5E0
ItemLocationKey ListItemLocation::FindLocationFor(CCItem *item)
{
    int index = 0;
    CCItem *other;
    unsigned int group;
    if (ItemLocation::GetItemCount() > 0)
    {
        do
        {
            other = (CCItem *)GetItemByIndex(index);
            if (item->IsStackable())
            {
                if (item->CanStack(other))
                {
                    return FindItemLocationOrInvalid(other);
                }
            }
            else if (item->CanMergeWith(other))
            {
                ItemLocationKey k = FindItemLocationOrInvalid(other);
                return ItemLocationKey(Make(index, k.a.hi));
            }
            index++;
        } while (index < ItemLocation::GetItemCount());
        group = other != 0 ? FindItemLocationOrInvalid(other).a.hi + 1 : 1;
    }
    else
    {
        group = 1;
    }
    return ItemLocationKey(Make(ItemLocation::GetItemCount(), group));
}
