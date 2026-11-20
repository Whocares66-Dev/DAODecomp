// Candidate for 0x009CEF90 FUN_009CEF90. Check: python tools/daocheck.py <this file>
// Lazily creates the 0x28-byte object stored at +0x0C of the owner; returns it (0 if the allocation failed).

struct GMemory { static void* __stdcall Alloc(unsigned int size); };

void* __fastcall FUN_009CED80(void* self);

struct Owner
{
    char pad0[0xc];
    void* object;   // +0x0C
};

// FUNCTION: 0x009CEF90
void* __fastcall FUN_009CEF90(Owner* self)
{
    if (self->object == 0)
    {
        void* mem = GMemory::Alloc(0x28);
        self->object = mem ? FUN_009CED80(mem) : 0;
    }
    return self->object;
}
