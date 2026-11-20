struct FeslCallback {
    void (__cdecl *invoke)(FeslCallback*, int, int);
    int unk24;
    void (__cdecl *fallback)(int, int);
};
__forceinline void Dispatch(FeslCallback* callback, int value, int context) {
    if (callback->invoke)
        callback->invoke(callback, value, context);
    else if (callback->fallback)
        callback->fallback(value, context);
}
// Invokes the registered callback with its context, if present.
// FUNCTION: 0x00422640
void __fastcall FUN_00422640(char* self, int, int value)
{
    Dispatch((FeslCallback*)(self + 0x20), value, *(int*)(self + 0x3c));
}
