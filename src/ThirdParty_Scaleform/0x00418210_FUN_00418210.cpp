struct FUN_00418210_Object {
    int pad0;
    int pad4;
    struct {
        volatile unsigned unk0;

        __forceinline operator unsigned() const {
            return unk0;
        }
    } unk8;

    bool FUN_00418210() const;
};

// Tests whether the mutex implementation field at offset 8 is zero.
// FUNCTION: 0x00418210
bool FUN_00418210_Object::FUN_00418210() const {
    return unk8 == 0;
}
