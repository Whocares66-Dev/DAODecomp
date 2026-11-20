// Candidate for 0x009D8190 FUN_009D8190. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Hash-table lookup: walks the chain of entries starting at slot idx, comparing the
// entry's id with idx and its 16-bit tag with *key; returns the matching slot or -1.
struct GHashEntry {
    int next;      // next slot in the chain, -1 at the end, -2 for an empty slot
    int id;        // slot number this entry belongs to
    short tag;     // key tag
};

struct GHashBlock {
    int header[2];
    GHashEntry entries[1];   // the real count is not needed for the lookup
};

class GHashTable {
public:
    GHashBlock* block;    // +0x00
    int FUN_009D8190(short* key, int idx);
};

// FUNCTION: 0x009D8190
int GHashTable::FUN_009D8190(short* key, int idx) {
    int cur = idx;
    GHashEntry* e = &block->entries[idx];
    if (e->next == -2 || e->id != idx) {
        return -1;
    }
    while (e->id != idx || e->tag != *key) {
        cur = e->next;
        if (cur == -1) {
            return -1;
        }
        e = &block->entries[cur];
    }
    return cur;
}
