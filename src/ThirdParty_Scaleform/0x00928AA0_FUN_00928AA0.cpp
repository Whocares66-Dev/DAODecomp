struct ScaleformThing {
    char pad0[0xf0];
    void* unkF0;
};

void __fastcall FUN_00926310(void* object);
namespace GMemory { void __stdcall Free(void* ptr); }

// Releases the object stored at +0xf0 and clears the field.
// FUNCTION: 0x00928AA0
void __fastcall FUN_00928AA0(ScaleformThing* self)
{
    void* ptr = self->unkF0;
    if (ptr) {
        FUN_00926310(ptr);
        GMemory::Free(ptr);
    }
    self->unkF0 = 0;
}
