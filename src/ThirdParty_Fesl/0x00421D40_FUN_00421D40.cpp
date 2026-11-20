#include <string.h>
struct TagFieldOwner { int FUN_0041FC40(const char*); void FUN_004202F0(const char*, char*, int); };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); }
// Initializes the telemetry token and enabled and disabled tag strings.
// FUNCTION: 0x00421D40
void* __fastcall FUN_00421D40(char* self, void*, TagFieldOwner* owner) {
    memset(self, 0, 0x100);
    owner->FUN_004202F0("telemetryToken", self, 0x100);
    char* p = self + 0x100;
    memset(p, 0, 0x400);
    int field = owner->FUN_0041FC40("enabled");
    if (field) DirtySDK::TagFieldGetString(field, p, 0x400, "");
    else *p = 0;
    p = self + 0x500;
    memset(p, 0, 0x400);
    field = owner->FUN_0041FC40("disabled");
    if (field) DirtySDK::TagFieldGetString(field, p, 0x400, "");
    else *p = 0;
    return self;
}
