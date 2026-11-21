struct Ref { unsigned length; int unk4; int refs; unsigned char text[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct RCPtr { Ref* p; void Assign(const RCPtr&); __forceinline unsigned Hash() const { unsigned length = p->length & 0x7fffffff; const unsigned char* text = p->text; return FUN_0090F100(text, length, 0x1505); } };
struct Item { RCPtr ref; float value; int extra; __forceinline void Assign(const Item& item) { ref.Assign(item.ref); value=item.value; extra=item.extra; } };
struct Input { RCPtr* first; Item* second; };
struct Output { RCPtr first; Item second; void* FUN_0090DAD0(Input*); __forceinline void Assign(Input* in) { first.Assign(*in->first); second.Assign(*in->second); } };
struct RefPair;
void __fastcall FUN_0090DA90(RefPair*);
struct Value { int state; RCPtr first; Item second; Value* FUN_0090DB20(const Value&); Value* FUN_0090DB70(Output*, int); };
typedef Value Dest;
typedef Output Source;
Dest* __fastcall FUN_0090DB70(Dest*, void*, Source*, int);
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct Table { unsigned count, mask; Value entries[1]; };
class GFxFontMapData { public: Table* table; void FUN_0090DDF0(unsigned); void FUN_0090E200(Input*, unsigned); };
// Inserts a pair into the font map's hash table.
// FUNCTION: 0x0090E200
void GFxFontMapData::FUN_0090E200(Input* input, unsigned hash) {
    struct { Value* empty; unsigned mask; } local;
    (unsigned volatile&)local.mask=0;
    if (!table) FUN_0090DDF0(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_0090DDF0((table->mask + 1) * 2);
    hash &= table->mask;
    const unsigned& index = hash;
    ++table->count;
    Value* entry = &table->entries[index];
    if (entry->state == -2) {
        Output tmp;
        tmp.FUN_0090DAD0(input);
        entry->FUN_0090DB70(&tmp, -1);
        FUN_0090DA90((RefPair*)&tmp);
        return;
    }
    unsigned next = index;
    local.mask = table->mask;
    do { next = (next + 1) & local.mask; } while (table->entries[next].state != -2);
    local.empty = &table->entries[next];
    RCPtr* first = &entry->first;
    Ref* ref = first->p;
    if ((first->Hash() & local.mask) == index) {
        if (local.empty) local.empty->FUN_0090DB20(*entry);
        ((Output*)first)->Assign(input);
        entry->state = next;
    } else {
        local.mask = table->mask;
        ref = first->p;
        unsigned home = first->Hash() & local.mask;
        Value* prev = &table->entries[home];
        while (prev->state != index) prev = &table->entries[prev->state];
        if (local.empty) local.empty->FUN_0090DB20(*entry);
        prev->state = next;
        ((Output*)first)->Assign(input);
        entry->state = -1;
    }
}
