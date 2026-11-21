namespace GMemory { void __stdcall Free(void*); }
struct Value { unsigned char type; void FUN_00983360(); };
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Node { RefObj* ref; Value value; char pad[12]; Node* next; };
struct Entry { int key; int unk; Node* node; };
struct Table { int unk; unsigned count; Entry entries[1]; };
struct Owner { Table* table; void FUN_009536D0(); };
__forceinline bool Finished(Owner* owner, unsigned i) { return !owner || !owner->table || i > owner->table->count; }
struct Iter { Owner* current; unsigned i; };
// Releases all nodes in the table and clears it.
// FUNCTION: 0x00955A40
void __fastcall FUN_00955A40(char* self) {
    Owner* owner = (Owner*)(self + 0xa14);
    Table* table = owner->table;
    Iter it;
    if (!table) { it.current = 0; it.i = 0; }
    else {
        unsigned i = 0;
        Entry* e = table->entries;
        do { if (e->key != -2) break; ++i; ++e; } while (i <= table->count);
        it.current = owner; it.i = i;
    }
    while (!Finished(it.current,it.i)) {
        Node* node = it.current->table->entries[it.i].node;
        for (; node; ) {
            Node* old = node; node = node->next;
            if (old->value.type >= 5) old->value.FUN_00983360();
            RefObj* ref = old->ref;
            if (--ref->refs == 0) ref->FUN_009802B0();
            GMemory::Free(old);

        }
        table = it.current->table;
        if (it.i <= table->count) {
            ++it.i;
            while (it.i <= table->count) { if (table->entries[it.i].key != -2) break; ++it.i; }
        }
    }
    owner->FUN_009536D0();
}



