struct Item;
struct Row;

struct Entry {
    Entry* next;
    Entry* prev;
    Item* item;
    Entry* rowNext;
    Entry* rowPrev;
    Entry* activePrev;
    Entry* activeNext;
    Row* row;
    unsigned short texture, x, width, unk26;
};

struct Row {
    unsigned short texture, y, height, available;
    Entry sentinel;
};

__forceinline void LinkRowEntry(Entry* sentinel, Entry* entry) {
    Entry* next = sentinel->rowNext;
    entry->rowPrev = sentinel;
    entry->rowNext = next;
    sentinel->rowNext->rowPrev = entry;
    sentinel->rowNext = entry;
}

// Owner is the same receiver used by the split operation at 0x009DD760.
struct Owner {
    unsigned unk00, firstTexture, unk08, textureWidth, textureHeight, rowHeight, rowsPerTexture;
    char pad1C[0x10];
    Entry* head;
    Entry* tail;
    unsigned count;
    char pad38[0x18];
    Entry* activeFirst;
    char pad54[0x1C];
    unsigned capacity;
    unsigned unk74;
    Row* rows;
    unsigned unk7C, used;

    Entry* FUN_009DD2C0(Row*, unsigned, unsigned);
    Item* FUN_009DF4E0(unsigned, unsigned, Entry*);
    Item* FUN_009DF610(unsigned, unsigned);
};

// Reserves horizontal space in the last texture row and fits the requested rectangle into it.
// FUNCTION: 0x009DF610
Item* Owner::FUN_009DF610(unsigned width, unsigned height) {
    if ((!used || rows[used - 1].available < width) && used < capacity) {
        unsigned n = used;
        unsigned texture = n / rowsPerTexture;
        unsigned band = n % rowsPerTexture;
        Row* row = &rows[n];
        row->texture = (unsigned short)(firstTexture + texture);
        row->y = (unsigned short)(rowHeight * band);
        row->height = (unsigned short)(band + 1 == rowsPerTexture ? textureHeight - row->y : rowHeight);
        row->available = (unsigned short)textureWidth;
        Entry* sentinel = &row->sentinel;
        sentinel->rowNext = sentinel;
        sentinel->rowPrev = sentinel;
        ++used;
    }

    Row* row = &rows[used - 1];
    unsigned available = row->available;
    if (width <= available) {
        unsigned size = available - width < width ? available : width;
        Entry* entry = FUN_009DD2C0(row, textureWidth - available, size);
        row->available -= entry->width;

        Entry* list = (Entry*)&head;
        entry->next = list->next;
        entry->prev = list;
        list->next->prev = entry;
        list->next = entry;
        ++count;
        LinkRowEntry(&row->sentinel, entry);

        Entry* active = (Entry*)pad38;
        entry->activeNext = activeFirst;
        entry->activePrev = active;
        active->activeNext->activePrev = entry;
        active->activeNext = entry;
        return FUN_009DF4E0(width, height, entry);
    }
    return 0;
}

