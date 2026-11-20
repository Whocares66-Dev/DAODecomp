class GMemory {
public:
    static void __stdcall Free(void*);
};

struct RefObj {
    int unk0[3];
    int refs;
    void FUN_009802B0();
};

struct Object;

struct State {
    Object* unk0;
    Object* unk4;
    unsigned char unk8;
};

struct Value {
    unsigned char type;
    unsigned char unk1[15];
};

void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00983360(Value*);

struct EntryData {
    State state;
    Value value;
};

struct Entry {
    int next;
    RefObj* ref;
    EntryData data;
};

struct Table {
    unsigned entryCount;
    unsigned sizeMask;
    Entry entries[1];
};

// Releases the occupied hash entries and frees the table.
// FUNCTION: 0x00926390
void __fastcall FUN_00926390(Table** table)
{
    if (*table) {
        unsigned mask = (*table)->sizeMask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*table)->entries[i];
            if (entry->next != -2) {
                EntryData* data = &entry->data;
                if (data->value.type >= 5)
                    FUN_00983360(&data->value);
                FUN_00980BF0(&data->state);
                RefObj* ref = entry->ref;
                if (--ref->refs == 0)
                    ref->FUN_009802B0();
                entry->next = -2;
            }
        }
        GMemory::Free(*table);
        *table = 0;
    }
}
