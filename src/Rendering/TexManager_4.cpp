#include "ECBase/ECString.h"
#include <map>
#include <string>
#include <utility>

class TexManager
{
public:
	static unsigned int* g_threadLoadingSlots[2];
	static ECBase::ECString g_threadLoadingNames[2];
	static void SetThreadLoadingName(unsigned int threadId, void* name);
};

unsigned int* TexManager::g_threadLoadingSlots[2];
ECBase::ECString TexManager::g_threadLoadingNames[2];

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

// From src/Rendering/0x00844ED0_TexManager_SetThreadLoadingName.cpp
// FUNCTION: 0x00844ED0
void TexManager::SetThreadLoadingName(unsigned int threadId, void* name)
{
	int i = 0;
	do {
		if (*g_threadLoadingSlots[i] == threadId) {
			g_threadLoadingNames[i] = *(const ECBase::ECString*)name;
			return;
		}
		i = i + 1;
	} while (i < 2);
}

// From src/Rendering/0x00847BE0_TexManager_TexturePool_FindShapeList.cpp
// FUNCTION: 0x00847BE0
FindResult* WMapEx::find_pair(FindResult* out, const std::wstring& key)
{
    *(int*)&out->it = 0;
    ((int*)&out->it)[1] = 0;
    out->found = false;
    WMap::iterator i = find(key);
    if (i != end()) {
        out->found = true;
        out->it = i;
    }
    return out;
}
