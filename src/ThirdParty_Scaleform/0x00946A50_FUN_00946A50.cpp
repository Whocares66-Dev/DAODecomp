struct ScaleformObject {
    int unk0;
    int unk4;
    int pad[6];
    unsigned char state;
    void FUN_00946A30();
    ScaleformObject* FUN_00946A50(ScaleformObject* object);
};

// Stores a Scaleform object and conditionally invokes its wrapped operation.
// FUNCTION: 0x00946A50
ScaleformObject* ScaleformObject::FUN_00946A50(ScaleformObject* object) {
    unk0 = (int)object;
    unk4 = 0;
    if (!(object->state & 0x80) && object->state != 1)
        object->FUN_00946A30();
    return this;
}

