#include <stdio.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
class FeslWrapper { public: void FUN_00433E30(int, int, int, const char*); };
extern FeslWrapper* DAT_00C1DA20;
namespace DirtySDK { int TagFieldGetNumber(int, int); }
// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void __stdcall FUN_00427130(TagFieldOwner* owner) {
    int buffer[64];
    int field = owner->FUN_0041FC40("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    int error = 0;
    if (reason == 4) error = -207;
    else if (reason == 2) error = -204;
    sprintf((char*)buffer, "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->FUN_00433E30(error, 4, 5, (char*)buffer);
}
