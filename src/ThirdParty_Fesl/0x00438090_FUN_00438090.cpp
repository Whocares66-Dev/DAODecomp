typedef void (__thiscall *Callback)(void*, int);

// Calls a callback for each non-null entry and the extra entry while tracking nesting.
// FUNCTION: 0x00438090
void __fastcall FUN_00438090(int* self, int, Callback callback, int arg)
{
    void** end = (void**)self[2];
    ++self[15];
    for (void** p = (void**)self[1]; p != end; ++p) {
        if (*p) callback(*p, arg);
    }
    if (self[14]) callback((void*)self[14], arg);
    --self[15];
}
