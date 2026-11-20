struct GFxEditTextCharacterData {
    char pad0[0x11c];
    int* target;
};
struct GFxEditTextCharacter {
    char pad0[0x9c];
    GFxEditTextCharacterData* data;
    void vfunction78(bool enable);
};
// FUNCTION: 0x0092B440
void GFxEditTextCharacter::vfunction78(bool enable) {
    int* p = data->target;
    if (p) {
        if (enable) *(unsigned short*)((char*)p + 0x64) |= 0x80;
        else *(unsigned short*)((char*)p + 0x64) &= 0xff7f;
    }
}
