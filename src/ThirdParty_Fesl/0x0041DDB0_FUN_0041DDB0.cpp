#include <string.h>
extern const char DAT_00AE1B1C[];

// Passes a string and its length through the object's virtual table.
// FUNCTION: 0x0041DDB0
void __fastcall FUN_0041DDB0(void* self, void*, const char* text)
{
    typedef void (__cdecl *Method)(void*, unsigned, const char*, const char*);
    (*(Method**)self)[5](self, strlen(text), DAT_00AE1B1C, text);
}
