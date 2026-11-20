typedef void (__thiscall *LogMethod)(void*, const char*);
typedef void (__thiscall *NotifyMethod)(void*, int, int);
extern void* DAT_00C1D9E8;

// Logs a broken connection and notifies the object at offset 0x33bc.
// FUNCTION: 0x00420850
void __fastcall FUN_00420850(void* self)
{
    void* logger = DAT_00C1D9E8;
    (*(LogMethod**)logger)[4](logger, "conn broken\n");
    void* target = *(void**)((char*)self + 0x33bc);
    (*(NotifyMethod**)target)[2](target, 0, 0);
}

