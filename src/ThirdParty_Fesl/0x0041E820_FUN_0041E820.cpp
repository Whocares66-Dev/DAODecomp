namespace DirtySDK {
    int __cdecl NetCritTry(int value);
}

// FUNCTION: 0x0041E820
bool __fastcall FUN_0041E820(int param_1)
{
    int result = DirtySDK::NetCritTry(*(int*)(param_1 + 4));
    return result > 0;
}
