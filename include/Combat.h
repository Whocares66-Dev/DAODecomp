#pragma once
// Drafted by tools/gen_headers.py for Combat: verify and fix; every line is
// from what matched files prove. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>
class CCObject;
namespace Math
{
class Vector4f;
}

class Combat
{
  public:
    static bool LineOfSight(CCObject *source, CCObject *target, unsigned int ignoreId,
                            const Math::Vector4f *from); // 0x0067C750: from is read with movaps
    static bool __cdecl LineOfSightToPoint(CCObject *obj, float *point,
                                           unsigned int ignoreId); // 0x0067C700
    int MergeAttackResults(int a, int b);                          // 0x0069F530

    char pad_0000[0x1]; // +0x0 to the end, nothing proves a field
};
typedef char Combat_size[sizeof(Combat) == 0x1 ? 1 : -1];
