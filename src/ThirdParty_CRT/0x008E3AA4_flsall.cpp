#include <stdio.h>
extern FILE** DAT_00C4CA80;
extern int DAT_00C4DAA0;
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" void _lock_file2(int, FILE*);
extern "C" void _unlock_file2(int, FILE*);
extern "C" int _fflush_nolock(FILE*);
#pragma optimize("s", on)
// FUNCTION: 0x008E3AA4
int __cdecl flsall(int mode)
{
    int count = 0, result = 0;
    _lock(1);
    __try {
        for (int i = 0; i < DAT_00C4DAA0; ++i) {
            if (DAT_00C4CA80[i] && (DAT_00C4CA80[i]->_flag & 0x83)) {
                _lock_file2(i, DAT_00C4CA80[i]);
                __try {
                    FILE* f = DAT_00C4CA80[i];
                    if (f->_flag & 0x83) {
                        if (mode == 1) {
                            if (_fflush_nolock(f) != -1) ++count;
                        } else if (mode == 0 && (f->_flag & 2)) {
                            if (_fflush_nolock(f) == -1) result = -1;
                        }
                    }
                } __finally { _unlock_file2(i, DAT_00C4CA80[i]); }
            }
        }
    } __finally { _unlock(1); }
    return mode == 1 ? count : result;
}
