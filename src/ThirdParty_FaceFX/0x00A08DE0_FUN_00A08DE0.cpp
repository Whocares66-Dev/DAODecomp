#include <string.h>
#pragma function(memcmp)
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
// Compares a counted string with a null-terminated string.
// FUNCTION: 0x00A08DE0
bool __cdecl FUN_00A08DE0(unsigned int* value, const char* text)
{
    if (text && value[2] == strlen(text)) {
        unsigned int count = value[2];
        if (!value[0]) {
            void* p = OC3Ent::Face::FxAlloc(16);
            void* old = (void*)value[0];
            value[0] = (unsigned int)p;
            unsigned int size = value[1];
            ((volatile unsigned*)value)[1] = 16;
            ((volatile unsigned*)value)[2] = 0;
            OC3Ent::Face::FxFree(old, size);
        }
        ((char*)value[0])[value[2]] = 0;
        return memcmp((void*)value[0], text, count) == 0;
    }
    return false;
}
