struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

// Sets or clears the corresponding Scaleform object flag bits.
// FUNCTION: 0x0097AFF0
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x600;
        return;
    }
    flags = (flags & 0xfdff) | 0x400;
}

