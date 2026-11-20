// Frees the block at +4 of a 12-byte record and clears its three pointer-sized fields.

struct ECMemory {
    static void __cdecl Free(void* p);
};

struct Record {
    int unk0;
    void* data;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00A53970
void __stdcall FUN_00A53970(Record* r)
{
    if (r->data != 0) {
        ECMemory::Free(r->data);
    }
    r->data = 0;
    r->unk8 = 0;
    r->unkC = 0;
}
