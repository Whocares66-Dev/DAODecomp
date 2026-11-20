namespace GMemory { void __stdcall Free(void* ptr); }
struct Payload {
    void FUN_009244B0(int);
    void* value;
};
struct Owner {
    int pad0[8];
    Payload* unk20;
    void FUN_009287C0();
};

// Frees the object stored at +0x20 and its owned buffer, then clears the field.
// FUNCTION: 0x009287C0
void Owner::FUN_009287C0()
{
    Payload* p = unk20;
    if (p != 0) {
        p->FUN_009244B0(0);
        if (p->value != 0)
            GMemory::Free(p->value);
        GMemory::Free(p);
    }
    unk20 = 0;
}

