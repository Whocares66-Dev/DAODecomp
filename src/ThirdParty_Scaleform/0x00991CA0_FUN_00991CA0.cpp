struct Entry {
    unsigned flags;
    union {
        struct {
            char pad04[12];
            int y;
            char pad14[2];
            unsigned short height;
            char pad18[5];
            signed char leading;
        } compact;

        struct {
            char pad04[12];
            int y;
            char pad14[4];
            unsigned height;
            char pad1C[12];
            short leading;
        } extended;
    };

    __forceinline bool IsCompact() const {
        return (unsigned char)(flags >> 31) & 1;
    }

    __forceinline unsigned Height() const {
        return IsCompact() ? compact.height : extended.height;
    }

    __forceinline int PositiveLeading() const {
        if (IsCompact())
            return compact.leading > 0 ? compact.leading : 0;
        return extended.leading > 0 ? extended.leading : 0;
    }

    __forceinline float Y() const {
        return IsCompact() ? (float)compact.y : (float)extended.y;
    }
};

struct Entries {
    Entry** data;
    unsigned size;
};

class ObjectView {
public:
    char pad0[0x2c];
    Entries entries;
    char pad34[0x14];
    float unk48;
    char pad4C[4];
    float unk50;

    bool FUN_00991C50(unsigned index);
    bool FUN_00991CA0(unsigned index);
};

// Walks backward from the requested entry and sets the first index in the visible range.
// FUNCTION: 0x00991CA0
bool ObjectView::FUN_00991CA0(unsigned index) {
    if (index >= entries.size)
        index = entries.size - 1;

    Entries* list = &entries;
    int current = index;
    unsigned count;
    if (!list || index >= (count = list->size) || (int)index < 0)
        return false;

    Entry** data = list->data;
    Entry** volatile savedData = data;
    Entry* entry = data[index];
    unsigned height = entry->Height();
    float limit = (float)(int)(entry->PositiveLeading() + height) + entry->Y() - unk50 + unk48;
    Entry** scanData = savedData;
    unsigned result = index;

    do {
        if ((unsigned)current >= count || current < 0 || scanData[current]->Y() < limit)
            break;
        result = index;
        --index;
        --current;
    } while ((int)index >= 0);

    return FUN_00991C50(result);
}
