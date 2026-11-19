// Candidate for 0x00844F30 TexManager::EnableAsyncLoading. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TexManager
{
public:
	static bool g_asyncLoadingEnabled;
	static void EnableAsyncLoading();
};

bool TexManager::g_asyncLoadingEnabled;

// FUNCTION: 0x00844F30
void TexManager::EnableAsyncLoading()
{
	g_asyncLoadingEnabled = true;
}
