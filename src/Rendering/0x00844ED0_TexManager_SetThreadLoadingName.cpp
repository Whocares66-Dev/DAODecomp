#include "ECBase/ECString.h"
template<> ECBase::PoolString& ECBase::PoolString::operator=(const wchar_t*);


class TexManager
{
public:
	static unsigned int* g_threadLoadingSlots[2];
	static ECBase::PoolString g_threadLoadingNames[2];
	static void SetThreadLoadingName(unsigned int threadId, void* name);
};

unsigned int* TexManager::g_threadLoadingSlots[2];
ECBase::PoolString TexManager::g_threadLoadingNames[2];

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
