struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

// Updates the flag word at +0x8c based on enabled.
// FUNCTION: 0x00964D90
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x180;
        return;
    }
    flags = (flags & 0xff7f) | 0x100;
}
