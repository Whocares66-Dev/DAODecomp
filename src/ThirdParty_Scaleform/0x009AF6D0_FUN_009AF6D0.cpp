// Smallest key among the items of an array: each item's key is its
// int at +0x18, or its 16-bit field at +0x16 when the item's flag sign bit is set.
// Returns 0 for an empty array.

struct Item {
    int flags;
    char pad4[0x12];
    unsigned short shortKey;
    int intKey;
};

struct ItemArray {
    Item** items;
    int count;

    __forceinline bool Valid(int i) const {return (unsigned)i < (unsigned)count && i >= 0;}
    int FUN_009AF6D0();
};

// FUNCTION: 0x009AF6D0
int ItemArray::FUN_009AF6D0() {
    if (count == 0) {
        return 0;
    }
    int i = 0;
    int best = 0x7fffffff;
    for (; Valid(i); i++) {
        Item* it = items[i];
        int key;
        if ((unsigned char)((unsigned)it->flags >> 31) & 1) {
            key = it->shortKey;
        } else {
            key = it->intKey;
        }
        if (key < best) {
            best = key;
        }
    }
    return best;
}



