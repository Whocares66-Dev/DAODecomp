#include <stdio.h>

struct TagSource { int FUN_0041FC40(char* buffer); };
struct FeslContext {
    TagSource* source;
    int index;
    unsigned char Read(char* out, int size);
};
namespace DirtySDK { void TagFieldGetString(int field, char* out, int size, const char* name); }

// FUNCTION: 0x00421A70
unsigned char FeslContext::Read(char* out, int size) {
    int local[16];
    sprintf((char*)local, "names.%d", index);
    int field = source->FUN_0041FC40((char*)local);
    if (field != 0) {
        DirtySDK::TagFieldGetString(field, out, size, (const char*)0x00ADFF52);
        index++;
        return 1;
    }
    *out = 0;
    return 0;
}
