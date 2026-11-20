typedef int errno_t;
errno_t _wctomb_s_l(int*, char*, unsigned int, unsigned int, void*);
#pragma optimize("s", on)
// FUNCTION: 0x008FF1FD wctomb_s
errno_t wctomb_s(int* sizeConverted, char* mbCh, unsigned int sizeInBytes, unsigned int wCh)
{
    return _wctomb_s_l(sizeConverted, mbCh, sizeInBytes, wCh, 0);
}

