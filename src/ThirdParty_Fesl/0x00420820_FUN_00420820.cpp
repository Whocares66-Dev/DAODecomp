typedef void (__thiscall *LogCall)(void*, const char*);
typedef void (__thiscall *NotifyCall)(void*, int, int);
extern void*** DAT_00C1D9E8;

// Logs a connection and notifies the associated object.
// FUNCTION: 0x00420820
void __fastcall FUN_00420820(void* self)
{
    ((LogCall)(*DAT_00C1D9E8)[4])(DAT_00C1D9E8, "conn made\n");
    void*** object = *(void****)((char*)self + 0x33bc);
    ((NotifyCall)(*object)[2])(object, 3, 0);
}

