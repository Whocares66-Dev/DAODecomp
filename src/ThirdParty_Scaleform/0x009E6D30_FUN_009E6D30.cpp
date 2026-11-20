struct Entry {
    int value;
    Entry* next;
};

struct Cursor {
    Entry* entry;
    unsigned index;
    unsigned previous;
    unsigned older;
};

struct Pages {
    unsigned count;
    unsigned pageCount;
    unsigned pageCapacity;
    Entry** pages;

    void FUN_009E4BD0(unsigned page);

    __forceinline void Add(const Entry& entry) {
        unsigned page = count >> 10;
        if (page >= pageCount)
            FUN_009E4BD0(page);
        pages[page][count & 1023] = entry;
        ++count;
    }

    __forceinline Entry* At(unsigned index) {
        return &pages[index >> 10][index & 1023];
    }
};

struct {
    int pad0[0x18c / 4];
    Pages entries;

    // Appends a distinct value to the chain and shifts the cursor's index history.
    // FUNCTION: 0x009E6D30
    __declspec(noinline) void FUN_009E6D30(Cursor* cursor, int value) {
        Entry entry = {value, 0};
        if (!cursor->entry) {
            Pages* p = &entries;
            p->Add(entry);
            cursor->entry = p->At(static_cast<const volatile unsigned&>(p->count) - 1);
            cursor->older = -1;
            cursor->previous = -1;
            cursor->index = p->count - 1;
        } else {
            Entry* old = entries.At(cursor->index);
            if (old->value != entry.value) {
                Pages* p = &entries;
                p->Add(entry);
                old->next = p->At(static_cast<const volatile unsigned&>(p->count) - 1);
                cursor->older = cursor->previous;
                cursor->previous = cursor->index;
                cursor->index = p->count - 1;
            }
        }
    }
} instance;

void use(Cursor* cursor, int value) {
    instance.FUN_009E6D30(cursor, value);
}

