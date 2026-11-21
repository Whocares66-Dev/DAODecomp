class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Object;
struct Dispatch {
    void* unk0;
    void (__fastcall *release)(Object*, int);
};
struct Object {
    int unk0;
    int unk4;
    Dispatch* unk8;
};
struct State {
    Object* unk0;
    Object* unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(State* state);

struct FreeListOwner;
struct RefObj {
    void* unk0;
    FreeListOwner* unk4;
    RefObj* unk8;
    int refs;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};
struct FUN_0097B320_t {
    int refs;
    int unk4;
    RefObj* second;
    RefObj* first;
    void ReleasePair();
};
struct Entry {
    int key;
    RefObj* ref;
    Object* target;
    FUN_0097B320_t* pair;
    State state;
};
struct Table {
    int unk0;
    int count;
    Entry entries[1];
};
struct FUN_00955BD0_t {
    Table* table;
    void FUN_00955BD0();
};

// Clears the table and releases the objects held by its occupied entries.
// FUNCTION: 0x00955BD0
void FUN_00955BD0_t::FUN_00955BD0()
{
    if (table) {
        unsigned mask = table->count;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* e = &table->entries[i];
            if (e->key != -2) {
                FUN_00980BF0(&e->state);
                FUN_0097B320_t* pair = e->pair;
                if (pair && --pair->refs <= 0) {
                    pair->ReleasePair();
                    GMemory::Free(pair);
                }
                if (e->target)
                    e->target->unk8->release(e->target, 0);
                RefObj* ref = e->ref;
                if (--ref->refs == 0)
                    ref->FUN_009802B0();
                e->key = -2;
            }
        }
        GMemory::Free(table);
        table = 0;
    }
}
