struct FeslObject {
    bool FUN_0041dc70(void* other);
    bool FUN_0041dce0(void* other);
};

// Compares and then tests the objects embedded at +0x10.
// FUNCTION: 0x00437500
int FUN_00437500(void* second, void* first) {
    FeslObject* a = (FeslObject*)((char*)first + 0x10);
    FeslObject* b = (FeslObject*)((char*)second + 0x10);
    if (b->FUN_0041dc70(a)) return -1;
    return !b->FUN_0041dce0(a);
}
