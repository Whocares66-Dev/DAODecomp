// Candidate for 0x005C8420 EC::ChunkManager::ClearGlobalFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ChunkManager {
public:
    static unsigned int s_globalFlags;
    static void ClearGlobalFlags(unsigned int bits);
};
}

unsigned int EC::ChunkManager::s_globalFlags;

// FUNCTION: 0x005C8420
void __cdecl EC::ChunkManager::ClearGlobalFlags(unsigned int bits)
{
    s_globalFlags = s_globalFlags & ~bits;
}
