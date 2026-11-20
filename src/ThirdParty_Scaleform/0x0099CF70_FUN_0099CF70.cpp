// Candidate for 0x0099CF70 FUN_0099CF70. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct EntryValue { char pad[16]; unsigned hash; };
struct Entry { int next; EntryValue* value; char pad[28]; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };

// Stand-in for the class whose first member is the table pointer (its member FUN_0099B9D0 is matched).
struct Owner {
    Table* table;
    unsigned FUN_0099B9D0(EntryValue** value, unsigned index);
    int FUN_0099C900(EntryValue** value);
    void* FUN_0099CF70(EntryValue** value, bool create);
};

// FUNCTION: 0x0099CF70
void* Owner::FUN_0099CF70(EntryValue** value, bool create)
{
    if (create) {
        Table* t = table;
        if (t == 0)
            return 0;
        int idx = (int)FUN_0099B9D0(value, (*value)->hash & t->mask);
        if (idx >= 0) {
            char* p = (char*)t + 0xc + idx * 0x24;
            if (p != 0)
                return p + 4;
        }
        return 0;
    }
    return (void*)FUN_0099C900(value);
}
