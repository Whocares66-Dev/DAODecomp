struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

// FUNCTION: 0x0097AFC0
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x60;
        return;
    }
    flags = (flags & 0xffdf) | 0x40;
}
