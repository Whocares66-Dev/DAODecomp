char* _getdcwd_nolock(int drive, char* dst, int size);
void _lock(int number);
void _unlock(int number);

#pragma optimize("s", on)
// FUNCTION: 0x008F177A
char* _getcwd(char* dst, int size) {
    char* retval;
    _lock(7);
    __try {
        retval = _getdcwd_nolock(0, dst, size);
    } __finally {
        _unlock(7);
    }
    return retval;
}
