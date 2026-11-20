extern void* DAT_00C1DA08;
void __fastcall FUN_0041F600(void*);
// Invokes the global service and dispatches operation 3 to the contained interface.
// FUNCTION: 0x00431C80
void __fastcall FUN_00431C80(void** self, void*, int value)
{
    void* p = ((void* (__thiscall *)(void*))(*(void***)DAT_00C1DA08)[14])(DAT_00C1DA08);
    FUN_0041F600(p);
    ((void (__thiscall *)(void*, int, int))(*(void***)self[1])[1])(self[1], 3, value);
}
