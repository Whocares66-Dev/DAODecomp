#include <string.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
#pragma pack(push,1)
struct Buffer { char first; int x1,x2,x3,x4,x5,x6,x7,x8; };
#pragma pack(pop)
struct Buffers { Buffer a, b, c; };
// Reads three domain partition fields into consecutive fixed-size strings.
// FUNCTION: 0x00422CF0
void FUN_00422CF0(char* out, TagFieldOwner* fields) {
    Buffer a = {0}, b = {0}, c = {0};
    int p = fields->FUN_0041FC40("domainPartition.domain");
    if (p) DirtySDK::TagFieldGetString(p, (&a.first), 33, ""); else (&a.first)[0] = 0;
    p = fields->FUN_0041FC40("domainPartition.subDomain");
    if (p) DirtySDK::TagFieldGetString(p, (&b.first), 33, ""); else (&b.first)[0] = 0;
    p = fields->FUN_0041FC40("domainPartition.Key");
    if (p) DirtySDK::TagFieldGetString(p, (&c.first), 33, ""); else (&c.first)[0] = 0;
    strncpy(out, (&a.first), 33);
    strncpy(out + 33, (&b.first), 33);
    strncpy(out + 66, (&c.first), 33);
}



