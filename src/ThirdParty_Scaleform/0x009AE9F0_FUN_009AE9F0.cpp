namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char unk4; };
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { int unk0, unk4; ItemOps* unk8; };
struct Context { char pad0[0xac4]; Ref* unk30; Item* unk34; };
// Clears an expired reference and returns its associated object.
// FUNCTION: 0x009AE9F0
Item** __fastcall FUN_00966F30(Context* self, void*, Item** out) {
    if (self->unk34 && !self->unk30->unk4) {
        Ref* ptr = self->unk30;
        if (ptr && --ptr->count == 0) GMemory::Free(ptr);
        self->unk30 = 0;
        self->unk34 = 0;
    }
    Item* item = self->unk34;
    if (item) {
        item->unk8->first(item);
        item->unk8->first(item);
    }
    *out = item;
    if (item) item->unk8->second(item, 0);
    return out;
}


