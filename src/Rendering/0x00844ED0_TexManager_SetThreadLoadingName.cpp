namespace std {
	struct wstring {
		int pad[7];
		wstring& operator=(const wchar_t* s);
	};
}

class TexManager
{
public:
	static unsigned int* g_threadLoadingSlots[2];
	static std::wstring g_threadLoadingNames[2];
	static void SetThreadLoadingName(unsigned int threadId, void* name);
};

unsigned int* TexManager::g_threadLoadingSlots[2];
std::wstring TexManager::g_threadLoadingNames[2];

// FUNCTION: 0x00844ED0
void TexManager::SetThreadLoadingName(unsigned int threadId, void* name)
{
	int i = 0;
	do {
		if (*g_threadLoadingSlots[i] == threadId) {
			g_threadLoadingNames[i] = (const wchar_t*)name;
			return;
		}
		i = i + 1;
	} while (i < 2);
}
