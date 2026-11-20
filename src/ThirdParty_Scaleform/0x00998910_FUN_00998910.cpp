struct Lookup { int* FUN_00922970(void*, void*, int); };
struct ScaleformThing {
    char pad0[0x18]; Lookup* unk18; char pad1[0x48];
    unsigned short unk64_0 : 1;
    unsigned short unk64_1 : 1;
    unsigned short unk64_2 : 4;
    unsigned short unk64_6 : 1;
    unsigned short unk64_7 : 9;
    bool FUN_00998910(void*, void*);
};
// Checks the lookup result and clears a flag when both flag bits are set.
// FUNCTION: 0x00998910
bool ScaleformThing::FUN_00998910(void* a, void* b) {
    if (unk18) {
        int* result = unk18->FUN_00922970(a, b, 1);
        if (result && *result == 3) {
            unsigned short value = *(unsigned short*)((char*)this + 0x64); if (((unsigned char)(value >> 1) & 1) && ((unsigned char)(value >> 6) & 1)) *(unsigned short*)((char*)this + 0x64) = value & 0xffbf;
        }
    }
    return true;
}
