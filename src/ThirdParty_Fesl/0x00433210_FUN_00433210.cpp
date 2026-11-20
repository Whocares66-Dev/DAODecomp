typedef void (__thiscall *Callback)(void*);
// Invokes the callback for each non-null entry and the final pointer.
// FUNCTION: 0x00433210
void __fastcall FUN_00433210(int* self, void*, Callback callback) {
    void** end = (void**)self[2];
    ++self[15];
    for (void** p = (void**)self[1]; p != end; ++p)
        if (*p) callback(*p);
    if (self[14]) callback((void*)self[14]);
    --self[15];
}
