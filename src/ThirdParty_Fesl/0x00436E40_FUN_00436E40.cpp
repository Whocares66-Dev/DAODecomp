#include <string.h>
struct FeslUnknown {
    void FUN_00436D30(const char*, unsigned int);
    void FUN_00436E40(const char*);
};
// Passes a string and its length to the underlying operation.
// FUNCTION: 0x00436E40
void FeslUnknown::FUN_00436E40(const char* s)
{
    if (!s) { FUN_00436D30(s, 0); return; }
    FUN_00436D30(s, strlen(s));
}
