// Candidate for 0x0084C430 TexManager::TGA::Is24BitTrueColor.

namespace TexManager {
struct TGA {
    static bool __cdecl IsRLETrueColor(const void* header);
    static bool __cdecl Is24BitTrueColor(const void* header);
};
}

// FUNCTION: 0x0084C430
namespace TexManager {
bool __cdecl TGA::Is24BitTrueColor(const void* header)
{
    if (IsRLETrueColor(header) || ((const unsigned char*)header)[2] == 2) {
        if (((const unsigned char*)header)[0x10] == 0x18) {
            return true;
        }
    }
    return false;
}
}
