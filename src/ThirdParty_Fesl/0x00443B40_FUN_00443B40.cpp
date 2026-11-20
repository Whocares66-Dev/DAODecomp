int __fastcall FUN_00443630(void*, __int64, __int64);
// Validates a Fesl packet header before forwarding it.
// FUNCTION: 0x00443B40
int __fastcall FUN_00443B40(void* context, __int64 first, __int64 second, float unused)
{
    int* packet = (int*)(int)first;
    if (*(__int64*)(packet + 4) >= 0x10000)
        return FUN_00443630(context, first, second);
    return 0;
}
