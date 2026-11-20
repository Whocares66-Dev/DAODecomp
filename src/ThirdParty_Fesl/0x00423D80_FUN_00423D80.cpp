#include <string.h>
struct UnknownObject { char pad[0x58]; char text[16]; void SetText(const char* value); };
// FUNCTION: 0x00423D80
void UnknownObject::SetText(const char* value)
{
    char* destination = text;
    if (value == 0) { *destination = 0; return; }
    strncpy(destination, value, 0x10);
}
