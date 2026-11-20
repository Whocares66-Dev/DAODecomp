#include <string.h>

// FUNCTION: 0x009B3B40
void __fastcall FUN_009B3B40(void* object)
{
    *(int*)((char*)object + 0x640) = 0;
    *(int*)((char*)object + 0x644) = 0;
    *(int*)((char*)object + 0x648) = 0;
    memset(object, 0, 0x640);
}
