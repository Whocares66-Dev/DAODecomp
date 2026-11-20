int __fastcall FUN_00443630(void*, __int64, __int64);
// Tests a packet's 64-bit value against 65536 and forwards qualifying arguments.
// FUNCTION: 0x00443B00
int __fastcall FUN_00443B00(void* context, __int64 first, __int64 second, __int64 unused)
{
    int* packet = (int*)(int)first;
    if (*(__int64*)(packet + 4) >= 65536)
        return FUN_00443630(context, first, second);
    return 0;
}
