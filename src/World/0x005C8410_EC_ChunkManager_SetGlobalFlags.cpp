// Candidate for 0x005C8410 EC::ChunkManager::SetGlobalFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
class ChunkManager {
public:
    static unsigned int s_globalFlags;
    static void SetGlobalFlags(unsigned int bits);
};
}

unsigned int EC::ChunkManager::s_globalFlags;

// FUNCTION: 0x005C8410
void __cdecl EC::ChunkManager::SetGlobalFlags(unsigned int bits)
{
    s_globalFlags = s_globalFlags | bits;
}
