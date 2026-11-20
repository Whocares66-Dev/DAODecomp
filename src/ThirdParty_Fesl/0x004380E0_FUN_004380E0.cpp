typedef void (__thiscall *Callback)(void*, int, int, int);
// Calls the callback for each non-null entry and the trailing entry.
// FUNCTION: 0x004380E0
void __fastcall FUN_004380E0(int* self, void*, Callback callback, int a, int b, int c)
{
    void** end = (void**)self[2];
    ++self[15];
    for (void** p = (void**)self[1]; p != end; ++p)
        if (*p) callback(*p, a, b, c);
    if (self[14]) callback((void*)self[14], a, b, c);
    --self[15];
}
