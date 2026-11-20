struct FxItem { int pad[18]; };
struct FxArray { FxItem* data; int count; int capacity; };
void __fastcall FUN_00A1B4A0(FxItem*);
namespace OC3Ent { namespace Face { struct Face { static void FxFree(void*, int); }; } }
// FUNCTION: 0x00A1BA10
void __fastcall FUN_00A1BA10(FxArray* self) {
    FxItem* p = self->data;
    FxItem* end = p + self->capacity;
    while (p != end) {
        if (p) FUN_00A1B4A0(p);
        p = (FxItem*)((char*)p + 0x48);
    }
    OC3Ent::Face::Face::FxFree(self->data, self->count * 0x48);
    self->data = 0;
    self->capacity = 0;
    self->count = 0;
}
