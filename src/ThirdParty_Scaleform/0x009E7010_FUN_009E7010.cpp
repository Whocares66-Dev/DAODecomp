struct Item {
    float y;
    int style;
    unsigned first, last, start, count;
    int unk18;
};

struct Entry;
struct Cursor {
    Entry* entry;
    unsigned index, previous, older;
    int style;
    Item* pending;
};

struct Chain {
    void* unk0;
    Cursor* cursor;
    unsigned vertex;
};

struct Slot {
    unsigned vertex;
    Cursor* cursor;
};

struct SlotArray {
    unsigned size, pageCount, pageCapacity;
    Slot** pages;
    __forceinline Slot& At(unsigned i) const {
        return pages[i >> 6][i & 63];
    }
};

struct Iterator {
    const SlotArray* array;
    unsigned index, remaining, last;
    Slot* slot;
    unsigned previous, current;
    int style;
    bool first;

    __forceinline Iterator(const SlotArray& a, const Item& item, Slot* initial) :
        array(&a), index(item.start), remaining(item.count), last(item.last),
        slot(initial), previous(initial->vertex), current(a.At(index).vertex),
        style(item.style), first(true) {}

    __forceinline bool Next() {
        first = false;
        if (!remaining)
            return false;
        --remaining;
        previous = current;
        slot = &array->At(index++);
        current = remaining ? array->At(index).vertex : last;
        style = slot->cursor ? slot->cursor->style : 0;
        return true;
    }
};

struct {
    char pad0[0x150];
    unsigned count;
    char pad154[8];
    Item** items;
    int unk160;
    SlotArray slots;
    void FUN_009E6D30(Cursor*, int);
    Cursor* FUN_009E6E40(int);

    __forceinline void AddPair(Cursor* c, unsigned value) {
        if (value != ~0u) {
            FUN_009E6D30(c, value | 0x40000000);
            FUN_009E6D30(c, value & 0xbfffffff);
        }
    }

    // Consumes a pending range and appends its vertex pairs to the affected chains.
    // FUNCTION: 0x009E7010
    void FUN_009E7010(Chain* chain, unsigned value) {
        Item* item = chain->cursor->pending;
        int style = chain->cursor->style;
        chain->cursor->pending = 0;
        Slot initial = {item->first, chain->cursor};
        Iterator it(slots, *item, &initial);
        do {
            if (it.previous != it.current) {
                if (it.first) {
                    FUN_009E6D30(chain->cursor, it.current);
                    AddPair(chain->cursor, value);
                } else {
                    if (it.style != style || !it.slot->cursor) {
                        Cursor* c = FUN_009E6E40(style);
                        it.slot->cursor = c;
                        if (it.previous != ~0u)
                            FUN_009E6D30(c, it.previous | 0x40000000);
                        if (it.current != ~0u)
                            FUN_009E6D30(c, it.current & 0xbfffffff);
                    }
                    if (it.remaining) {
                        AddPair(it.slot->cursor, value);
                    } else {
                        chain->cursor = it.slot->cursor;
                        FUN_009E6D30(chain->cursor, value | 0x40000000);
                    }
                }
            }
        } while (it.Next());
        unsigned last = count - 1;
        if (item == &items[last >> 4][last & 15]) {
            if (item->start < slots.size)
                slots.size = item->start;
            unsigned size = static_cast<const volatile unsigned&>(count);
            if (size)
                count = size - 1;
        }
    }
} instance;

void use(Chain* chain, unsigned value) {
    instance.FUN_009E7010(chain, value);
}
