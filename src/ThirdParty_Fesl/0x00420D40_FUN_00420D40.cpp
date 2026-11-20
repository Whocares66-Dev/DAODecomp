__int64 __cdecl _time64(__int64* timer);

// FUNCTION: 0x00420D40
__int64 FUN_00420D40() {
    __int64 result;
    _time64(&result);
    return result;
}
