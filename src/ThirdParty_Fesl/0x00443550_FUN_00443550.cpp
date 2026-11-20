int FUN_0041E210(int size);
struct FeslObject {
    int FUN_004430B0(int value);
};

// Forwards one argument to the object returned by the allocator.
// FUNCTION: 0x00443550
int FUN_00443550(int value) {
    FeslObject* object = (FeslObject*)FUN_0041E210(0x130);
    if (object != 0)
        return object->FUN_004430B0(value);
    return 0;
}
