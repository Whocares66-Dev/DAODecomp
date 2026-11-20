#include <string.h>
struct StringRef { int pad[3]; int refs; };
struct Store { StringRef* FUN_00980310(const char* text, int length, int flags); };
struct RefCountedStringManager { int pad0[30]; volatile int unk78; int* FUN_0091FA10(int* out, const char* text); };
// Creates a counted string from the supplied text.
// FUNCTION: 0x0091FA10
int* RefCountedStringManager::FUN_0091FA10(int* out, const char* text) {
    int owner = this->unk78;
    int length = strlen(text);
    Store* store = (Store*)((char*)owner + 0x23c);
    StringRef* result = store->FUN_00980310(text, length, 0);
    result->refs += 1;
    *out = (int)result;
    return out;
}
