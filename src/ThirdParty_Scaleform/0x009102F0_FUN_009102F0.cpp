namespace GMemory { void __stdcall Free(void*); }
void* __fastcall FUN_009169A0(void*);
// Obtains a buffer, forwards it to one of two receivers, and frees it.
// FUNCTION: 0x009102F0
void __stdcall FUN_009102F0(char* p, int unused)
{
    void* context = *(void**)(p + 0x310);
    if (!context) context = p + 0x30;
    void* buffer = FUN_009169A0(context);
    void* value = *(void**)(*(char**)(p + 0x18) + 0x14);
    if (*(int*)(p + 0x2e4) == 1) {
        void* obj = *(void**)(p + 0x2e8);
        (*(void (__thiscall **)(void*, void*, void*))(*(char***)obj + 0x0e))(obj, buffer, value);
    } else {
        void* obj = *(void**)(p + 0x28);
        (*(void (__thiscall **)(void*, void*, void*))(*(char***)obj + 1))(obj, buffer, value);
    }
    GMemory::Free(buffer);
}
