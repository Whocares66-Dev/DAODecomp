namespace std { class bad_alloc { int pad[3]; public: bad_alloc(int); }; }
void* operator_new(unsigned int);
extern int DAT_00B93078;
__declspec(noreturn) void __stdcall _CxxThrowException(void*, void*);
// Allocates storage for four-byte elements, checking for overflow.
// FUNCTION: 0x00898B90
void* __stdcall FUN_00898B90(unsigned int count)
{
    if (count <= 0) count = 0;
    else if (0xffffffffu / count < 4) {
        std::bad_alloc local(0);
        _CxxThrowException(&local, &DAT_00B93078);
    }
    count *= 4;
    return operator_new(count);
}
