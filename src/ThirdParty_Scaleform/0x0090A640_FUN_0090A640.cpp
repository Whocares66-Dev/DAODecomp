#include <string.h>
#include <setjmp.h>

// Copies an error message into the context and jumps to its recovery point.
// FUNCTION: 0x0090A640
void FUN_0090A640(void** context)
{
    char message[200];
    char* p = (char*)*context;
    (*(void (__cdecl **)(void**, char*))(p + 0xc))(context, message);
    strcpy_s(p + 0x84, 200, message);
    longjmp(**(jmp_buf**)(p + 0x14c), 1);
}
