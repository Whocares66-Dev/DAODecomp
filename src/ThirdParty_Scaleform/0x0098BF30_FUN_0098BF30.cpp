class GFxTextParagraphFormat;
struct FormatTable;

struct FormatOwner {
    int FUN_00985120();
    void FUN_0098BC90(FormatTable*, GFxTextParagraphFormat*);

    char pad0[0x1c];
    int unk1C;
};

struct Entries {
    FormatOwner** items;
    int count;
};

struct Iterator {
    Entries* entries;
    int index;

    __forceinline bool IsFinished() const {
        return !entries || index < 0 || index >= entries->count;
    }

    __forceinline FormatOwner* operator*() const {
        return entries->items[index];
    }

    __forceinline Iterator operator++(int) {
        Iterator old = *this;
        if (index < entries->count)
            ++index;
        return old;
    }
};

struct FUN_00987A30_Object {
    char pad0[0x10];
    FormatTable* table;
    Entries unk14;

    Iterator Get(int, int*);
    void FUN_0098BF30(GFxTextParagraphFormat*, int, int);
};

extern char DAT_00C3FB72;
int FUN_00985FE0(Entries*, const int*, const char*);

Iterator FUN_00987A30_Object::Get(int key, int* distance) {
    Iterator result;
    int index = FUN_00985FE0(&unk14, &key, &DAT_00C3FB72);
    if (index != -1) {
        if (distance)
            *distance = key - unk14.items[index]->unk1C;
        result.entries = &unk14;
        result.index = index;
    } else {
        result.entries = 0;
        result.index = -1;
    }
    return result;
}

// Applies the format to each paragraph whose start lies in the requested range.
// FUNCTION: 0x0098BF30
void FUN_00987A30_Object::FUN_0098BF30(GFxTextParagraphFormat* format, int start, int end) {
    int distance;
    Iterator it = Get(start, &distance);
    unsigned remaining = unsigned(end) - unsigned(start);


    while (!it.IsFinished()) {
        FormatOwner* paragraph = *it;
        if (distance == 0)
            paragraph->FUN_0098BC90(table, format);
        if (!remaining)
            break;

        unsigned length = paragraph->FUN_00985120();
        unsigned last = remaining > length ? length : unsigned(distance) + remaining;
        remaining += unsigned(distance) - last;
        distance = 0;
        it++;
    }
}
