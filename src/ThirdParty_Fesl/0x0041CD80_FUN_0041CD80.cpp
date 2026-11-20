extern char DAT_00ADFF52;

// Calls the callback at offset 4 if it is present.
// FUNCTION: 0x0041CD80
int __fastcall FUN_0041CD80(void **self, int, int arg1, int arg2)
{
    typedef int (__cdecl *Callback)(int, const void*, int);
    Callback callback = (Callback)self[1];
    if (!callback) return 0;
    return callback(arg1, &DAT_00ADFF52, arg2);
}
