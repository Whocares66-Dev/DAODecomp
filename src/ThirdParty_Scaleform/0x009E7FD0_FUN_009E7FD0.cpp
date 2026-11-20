struct Entry { char pad[0xc]; unsigned int lo; unsigned int hi; char pad2[4]; };
struct EntryPage { Entry e[64]; };
struct EntryList { char pad[0x1c]; unsigned int count; char pad2[8]; EntryPage** pages; };

struct Owner {
    char pad[0xf4];
    unsigned int maxEnd;
    void FUN_009E61B0(Entry* e, unsigned int off);
    void FUN_009E7FD0(EntryList* list, unsigned int off);
};

// Applies an offset to every entry's range and tracks the largest end.
// FUNCTION: 0x009E7FD0
void Owner::FUN_009E7FD0(EntryList* list, unsigned int off)
{
    for (unsigned int i = 0; i < list->count; i++) {
        Entry* e = &list->pages[i >> 6]->e[i & 0x3f];
        unsigned int a = e->lo + off;
        unsigned int b = e->hi + off;
        if (a != b) {
            FUN_009E61B0(e, off);
            if (a > maxEnd) maxEnd = a;
            if (b > maxEnd) maxEnd = b;
        }
    }
}
