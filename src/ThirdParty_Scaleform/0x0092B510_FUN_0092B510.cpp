struct GFxEditTextCharacter {
    char pad0[0x98];
    void* unk98;
    void* unk9C;
    char padA0[0x24];
    unsigned short unkC4a : 2;
    unsigned short unkC4b : 1;
    unsigned short unkC4c : 8;
    unsigned short unkC4d : 1;
    int vfunction81() const;
};
// Checks flags and the active text state.
// FUNCTION: 0x0092B510
int GFxEditTextCharacter::vfunction81() const
{
    if (!((unsigned char)(*(unsigned short*)((char*)this + 0xc4) >> 11) & 1)) {
        unsigned char state;
        int item = *(int*)((char*)unk9C + 0x11c);
        if (item) state = *(unsigned char*)(item + 0x64) & 1;
        else state = (*(unsigned char*)((char*)unk98 + 0x50) >> 3) & 1;
        if (!state && !((unsigned char)(*(unsigned short*)((char*)this + 0xc4) >> 2) & 1)) return 1;
    }
    return 0;
}



