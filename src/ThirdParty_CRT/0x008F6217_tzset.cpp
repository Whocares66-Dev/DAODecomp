extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" void _tzset_nolock();
extern int DAT_00C3F8F4;
#pragma optimize("s", on)
// FUNCTION: 0x008F6217
void __tzset() {
    if (!DAT_00C3F8F4) {
        _lock(6);
        __try {
            if (!DAT_00C3F8F4) {
                _tzset_nolock();
                ++DAT_00C3F8F4;
            }
        } __finally {
            _unlock(6);
        }
    }
}


