#pragma once
// ItemLocationKey: where an item sits in an ItemLocation (a list's index and
// stacking group, or a slot and weapon set). sizeof 0x18 (structs.csv: six
// dword copies 0x0062EE79-0x0062EE96). The invalid key {0,0,0xFF,-1,-1,-1} is
// what ItemMove::ItemMove writes at 0x0076181D-0x00761833 and what CItem::CItem
// copies from ItemLocation::s_invalidLocation (0x00C1CEF8). ItemMove::ItemMove
// stores the first two words, then the -1 for the rest: the key is built in two
// parts, which a flat constructor does not give (it loads the -1 first).
// Used when the caller initializes all six key fields.
struct UninitializedItemLocationKey
{
    // Not value-initialized: a tag passed by value stores nothing.
    UninitializedItemLocationKey()
    {
    }
};

struct ItemLocationKeyHead
{
    unsigned int index; // +0x0: the item's index in a list location; 0 in a slot
                        // location's keys
    unsigned int group; // +0x4: the item's stacking group id; 0 in a slot location's keys
    explicit ItemLocationKeyHead(UninitializedItemLocationKey)
    {
    }
    ItemLocationKeyHead()
    {
        index = 0;
        group = 0;
    }
    ItemLocationKeyHead(unsigned int i, unsigned int g)
    {
        index = i;
        group = g;
    }
};
struct ItemLocationKeySlotSet
{
    unsigned int slot; // +0x8 in the key, 0xFF for an invalid or list location
    int set;           // +0xC in the key, -1 without a weapon set
    explicit ItemLocationKeySlotSet(UninitializedItemLocationKey)
    {
    }
    ItemLocationKeySlotSet()
    {
        slot = 0;
        set = 0;
    }
    ItemLocationKeySlotSet(unsigned int s, int t)
    {
        slot = s;
        set = t;
    }
};
struct ItemLocationKeyTail : ItemLocationKeySlotSet
{
    int reserved10; // +0x10: always -1, never read separately
    int reserved14; // +0x14: always -1, never read separately
    ItemLocationKeyTail(const ItemLocationKeySlotSet &p) : ItemLocationKeySlotSet(p)
    {

        reserved10 = -1;
        reserved14 = -1;
    }
    explicit ItemLocationKeyTail(unsigned int slotNumber)
    {
        reserved10 = -1;
        reserved14 = -1;
        set = -1;
        slot = slotNumber;
    }
    explicit ItemLocationKeyTail(UninitializedItemLocationKey tag) : ItemLocationKeySlotSet(tag)
    {
    }
    ItemLocationKeyTail()
    {
        slot = 0xFF;
        set = -1;
        reserved10 = -1;
        reserved14 = -1;
    }
};
// The key has a destructor of its own: ItemLocation::MoveItemTo (0x00762990)
// destroys the temporary that FindItemLocationOrInvalid returns, which needs
// the unwinding state a trivial type does not get.
struct ItemLocationKey : ItemLocationKeyHead, ItemLocationKeyTail
{
    explicit ItemLocationKey(UninitializedItemLocationKey tag) : ItemLocationKeyHead(tag), ItemLocationKeyTail(tag)
    {
    }
    ItemLocationKey()
    {
    }
    explicit ItemLocationKey(const ItemLocationKeySlotSet &ss) : ItemLocationKeyTail(UninitializedItemLocationKey())
    {
        static_cast<ItemLocationKeySlotSet &>(*this) = ss;
        reserved10 = -1;
        reserved14 = -1;
    }
    ItemLocationKey(unsigned int i, unsigned int g) : ItemLocationKeyHead(i, g)
    {
    }
    ItemLocationKey(unsigned int i, unsigned int g, const ItemLocationKeySlotSet &ss)
        : ItemLocationKeyHead(i, g), ItemLocationKeyTail(ss)
    {
    }
    // EquipmentItemIteratorImpl::CurrentLocation 0x007972B0: the head, the slot
    // and set, then the last two words in the executable's order (high first),
    // as SlotItemLocation::FindItemLocation 0x007F5080 writes them.
    ItemLocationKey(__int64 headBits, const ItemLocationKeySlotSet &ss)
        : ItemLocationKeyTail(UninitializedItemLocationKey())
    {
        *reinterpret_cast<__int64 *>(&index) = headBits;
        ItemLocationKeySlotSet::operator=(ss);
        *static_cast<volatile int *>(&reserved14) = -1;
        *static_cast<volatile int *>(&reserved10) = -1;
    }
    ItemLocationKey(const ItemLocationKeyHead &head) : ItemLocationKeyHead(head)
    {
    }
    // 0x00652340: an equipment key from a (slot, weapon set) pair (GETITEMINEQUIPSLOT 0x00669C70 / 0x006D8560)
    explicit ItemLocationKey(int *slotAndSet);
    ItemLocationKey(const ItemLocationKeyHead &head, unsigned int slotNumber)
        : ItemLocationKeyHead(head), ItemLocationKeyTail(slotNumber)
    {
    }
    ~ItemLocationKey()
    {
    }
};
