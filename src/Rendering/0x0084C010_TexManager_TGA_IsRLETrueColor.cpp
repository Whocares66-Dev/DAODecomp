#include <string.h>

namespace TexManager {
struct TGA {
    static bool __cdecl IsRLETrueColor(const void* header);
};
}

// FUNCTION: 0x0084C010
namespace TexManager {
bool __cdecl TGA::IsRLETrueColor(const void* header)
{
    unsigned char local[12] = {0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (memcmp(local, header, 12) == 0)
        return true;
    return false;
}
}
