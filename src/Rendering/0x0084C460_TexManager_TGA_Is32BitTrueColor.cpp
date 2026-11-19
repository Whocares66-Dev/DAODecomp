// Candidate for 0x0084C460 TexManager::TGA::Is32BitTrueColor.

namespace TexManager {
struct TGA {
    static bool __cdecl IsRLETrueColor(const void* header);
    static bool __cdecl Is24BitTrueColor(const void* header);
    static bool __cdecl Is32BitTrueColor(const void* header);
    static const void* __cdecl GetFormatInfo(const void* header);
};
}

// FUNCTION: 0x0084C460
namespace TexManager {
bool __cdecl TGA::Is32BitTrueColor(const void* header)
{
    const unsigned char* p = (const unsigned char*)header;
    if (IsRLETrueColor(header) || p[2] == 2) {
        if (p[0x10] == 0x20) {
            return true;
        }
    }
    return false;
}
}
