void __fastcall FUN_00A0A5A0(void*);
namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
// Clears the owned FaceFX allocation after running the object's cleanup routine.
// FUNCTION: 0x00A0A870
void __fastcall FUN_00A0A870(void* self) {
    FUN_00A0A5A0(self);
    void*& value = *(void**)self;
    if (value) {
        OC3Ent::Face::FxFree(value, 0x0c);
        value = 0;
    }
}
