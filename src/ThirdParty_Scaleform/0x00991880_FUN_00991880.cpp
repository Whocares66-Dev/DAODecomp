struct ObjectView {
    char pad0[0x14e];
    unsigned char flags;
    void FUN_00995980();
    void FUN_009917C0();
    void FUN_00991880();
};

// Clears the object's two update flags before forwarding to its next stage.
// FUNCTION: 0x00991880
void ObjectView::FUN_00991880()
{
    if ((flags & 3) != 0) {
        FUN_00995980();
        flags &= 0xfc;
    }
    FUN_009917C0();
}
