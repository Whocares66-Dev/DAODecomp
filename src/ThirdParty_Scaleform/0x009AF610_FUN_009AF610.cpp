struct Item {
    unsigned flags : 31;
    unsigned compact : 1;
    int unk04;
    union {
        struct { int unk08, unk0C, y; unsigned short width, height; } small;
        struct { int unk08, unk0C, y, width, height; } large;
    };

    __forceinline bool IsCompact() const { return compact ? true : false; }
    __forceinline int Width() const { return IsCompact() ? small.width : large.width; }
    __forceinline int Height() const { return IsCompact() ? small.height : large.height; }
    __forceinline float Y() const {
        if (IsCompact())
            return (float)small.y;
        return (float)large.y;
    }
};

struct State {
    Item** items;
    unsigned count;
    char pad08[12];
    unsigned index;
    int unk18;
    float start;
    int unk20;
    float end;

    bool FUN_009AF610(float position) const;
};

// Tests whether the selected item's shifted vertical span crosses the viewport extent plus 20.
// FUNCTION: 0x009AF610
bool State::FUN_009AF610(float position) const {
    if (index < count) {
        const Item* item = items[index];
        if (item->Width() && item->Height()) {
            float y = item->Y();
            float offset = position;
            position = end - start;
            if ((double)y + offset <= position + 20.0) {
                if ((double)y + (float)item->Height() + offset >
                    (float)(static_cast<const volatile float&>(end) - start) + 20.0)
                    return true;
            }
        }
    }
    return false;
}
