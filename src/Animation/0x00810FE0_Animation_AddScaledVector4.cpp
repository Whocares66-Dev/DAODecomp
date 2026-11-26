#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};

}

namespace Animation {
void __stdcall AddScaledVector4(void* dest, void* vec, float scale);
}

// FUNCTION: 0x00810FE0
void __stdcall Animation::AddScaledVector4(void* dest, void* vec, float scale)
{
    int local_20[4];
    int local_10[4];
    void* other = Math::Vector4f::Scaled_cdecl(local_20, scale, vec);
    int* puVar1 = (int*)((Math::VectorUA4f*)dest)->Add(local_10, other);
    int* d = (int*)dest;
    d[0] = puVar1[0];
    d[1] = puVar1[1];
    d[2] = puVar1[2];
    d[3] = puVar1[3];
}
