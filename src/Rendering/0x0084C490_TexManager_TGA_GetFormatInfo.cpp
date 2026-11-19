// Candidate for 0x0084C490 TexManager::TGA::GetFormatInfo.

namespace TexManager {
struct TGA {
    static bool __cdecl Is24BitTrueColor(const void* header);
    static bool __cdecl Is32BitTrueColor(const void* header);
    static const void* __cdecl GetFormatInfo(const void* header);
};
}

extern int DAT_00b2b4c0;

// FUNCTION: 0x0084C490
namespace TexManager {
const void* __cdecl TGA::GetFormatInfo(const void* header)
{
    static int s_formatInfo[5] = { 3, 4, 4, 0, 0 };
    if (Is24BitTrueColor(header)) {
        return s_formatInfo;
    }
    unsigned mask = Is32BitTrueColor(header) ? 0xffffffffu : 0u;
    return (const void*)(mask & (unsigned)&DAT_00b2b4c0);
}
}
