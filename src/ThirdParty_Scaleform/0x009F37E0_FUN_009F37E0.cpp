struct PageTable { unsigned count, capacity, unk8; unsigned **pages; void FUN_009F1100(unsigned); };
struct FUN_009F2750_Data;
void FUN_009F2750(FUN_009F2750_Data*);
extern unsigned DAT_00B555B0[];
extern unsigned DAT_00B555AC[];
struct FUN_009F37E0_Data { char pad[0x34]; unsigned **source; char pad38[0x10]; PageTable table; };
// Traverses linked entries and records their paired indices in a page table.
// FUNCTION: 0x009F37E0
bool __fastcall FUN_009F37E0(FUN_009F37E0_Data* self, void*, unsigned start) {
    PageTable* t = &self->table;
    bool found = false;
    unsigned last = 0x7fffffff; unsigned pos = 0;
    t->count = 0;
    unsigned current = start;
    volatile unsigned previous;
    for (;;) {
        previous = current;
        unsigned page = t->count >> 6;
        if (page >= t->capacity) t->FUN_009F1100(page);
        t->pages[page][t->count & 63] = current;
        ++t->count;
        unsigned side = current & 3;
        page = (volatile unsigned&)t->count >> 6;
        current &= ~3u;
        current |= DAT_00B555B0[side];
        unsigned next = current;
        if (page >= t->capacity) t->FUN_009F1100(page);
        t->pages[page][t->count & 63] = next;
        ++t->count;
        if (*(unsigned*)&previous == last || next == last) { t->count = 0; return 1; }
        int idx = (int)next >> 2;
        current = self->source[(unsigned)idx >> 6][7 + (idx & 63)*15 + (next & 3)];
        if (current == start) { found = true; break; }
        if ((int)current < 0) break;
        last = self->table.pages[pos >> 6][pos & 63];
        ++pos;
    }
    FUN_009F2750((FUN_009F2750_Data*)t);
    if (!found) {
        int idx = (int)start >> 2;
        current = self->source[(unsigned)idx >> 6][7 + (idx & 63)*15 + (start & 3)];
        for (;;) {
            if ((int)current < 0) return 0;
            previous = current;
        unsigned page = t->count >> 6;
            if (page >= t->capacity) t->FUN_009F1100(page);
            t->pages[page][t->count & 63] = current;
            ++t->count;
            unsigned side = current & 3;
        page = (volatile unsigned&)t->count >> 6;
        current &= ~3u;
        current |= DAT_00B555AC[side];
        unsigned next = current;
            if (page >= t->capacity) t->FUN_009F1100(page);
            t->pages[page][t->count & 63] = next;
            ++t->count;
            if (*(unsigned*)&previous == last || next == last) break;
            last = self->table.pages[pos >> 6][pos & 63];
            ++pos;
            idx = (int)next >> 2;
            current = self->source[(unsigned)idx >> 6][7 + (idx & 63)*15 + (next & 3)];
        }
        t->count = 0;
    }
    return 1;
}


