struct FeslCallback {
    void (__cdecl *callback)(FeslCallback*, int, void*, int);
    int unk4;
    void (__cdecl *fallback)(int, void*, int);
};
struct FeslObject {
    char pad0[8];
    FeslCallback callback;
    char pad14[0x28];
    int unk3C[4];
    int unk4C;
    void FUN_00422670(int value);
};
__forceinline void dispatch(FeslCallback* cb, int value, void* data, int extra) {
    if (cb->callback) cb->callback(cb, value, data, extra);
    else if (cb->fallback) cb->fallback(value, data, extra);
}
// Invokes the registered callback, or its fallback, with the object's data.
// FUNCTION: 0x00422670
void FeslObject::FUN_00422670(int value) {
    dispatch(&callback, value, unk3C, unk4C);
}
