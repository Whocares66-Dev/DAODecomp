// Candidate for 0x008478F0 TexManager::EnableTexturePool. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TexManager
{
public:
	static bool g_texturePoolEnabled;
	static void EnableTexturePool();
};

bool TexManager::g_texturePoolEnabled;

// FUNCTION: 0x008478F0
void TexManager::EnableTexturePool()
{
	g_texturePoolEnabled = true;
}
