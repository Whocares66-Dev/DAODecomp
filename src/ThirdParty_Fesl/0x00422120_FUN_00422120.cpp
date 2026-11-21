#include <stdio.h>
struct TagFieldOwner { int FUN_0041FC40(const char*); };
namespace DirtySDK { int __cdecl TagFieldGetString(int, char*, int, const char*); }
class FeslEnum { public: void Init(int, const char*, const char*); };
__forceinline bool readString(TagFieldOwner* owner, const char* key, char* out) { int v = owner->FUN_0041FC40(key); if (v) { DirtySDK::TagFieldGetString(v, out, 32, ""); return true; } out[0] = 0; return false; }
// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool __fastcall FUN_00422120(TagFieldOwner** self, void*, char* out)
{
    int storage[16];
    char* key = (char*)storage;
    sprintf(key, "achiGrpDefs.%d.name", (int)self[1]);
    if (!readString(self[0], key, out)) return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", (int)self[1]);
    ((FeslEnum*)(out + 32))->Init((int)self[0], key, "}");
    self[1] = (TagFieldOwner*)((int)self[1] + 1);
    return true;
}
