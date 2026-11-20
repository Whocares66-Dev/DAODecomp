wchar_t* _wgetdcwd_nolock(int drive, wchar_t* dst, int size);
void _lock(int number);
void _unlock(int number);

#pragma optimize("s", on)
// FUNCTION: 0x008E1DE5
wchar_t* _wgetcwd(wchar_t* dst, int size) {
    wchar_t* retval;
    _lock(7);
    __try {
        retval = _wgetdcwd_nolock(0, dst, size);
    } __finally {
        _unlock(7);
    }
    return retval;
}
