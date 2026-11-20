struct ScaleformObject {
    unsigned char pad[0x14e];
    unsigned char flags;
    void FUN_00995980();
    bool ProcessFlags();
};
// FUNCTION: 0x009966C0
bool ScaleformObject::ProcessFlags() {
    if ((flags & 3) != 0) {
        FUN_00995980();
        flags &= 0xfc;
        return true;
    }
    return false;
}
