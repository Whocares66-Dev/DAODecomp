#include <string.h>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
void* __cdecl memcpy(void*, const void*, unsigned int);
class FaceString {
public:
    char* data;
    unsigned int size;
    FaceString* FUN_00A0DEA0(const char* text);
};
// Allocates and copies a null-terminated string.
// FUNCTION: 0x00A0DEA0
FaceString* FaceString::FUN_00A0DEA0(const char* text) {
    unsigned int count = strlen(text);
    size = count + 1;
    data = (char*)OC3Ent::Face::FxAlloc(count + 1);
    memcpy(data, text, count);
    data[count] = 0;
    return this;
}



