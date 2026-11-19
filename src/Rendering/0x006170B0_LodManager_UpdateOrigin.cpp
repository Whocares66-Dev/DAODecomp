// Candidate for 0x006170B0 LodManager::UpdateOrigin. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>

extern int g_clientExoApp;

class CClientExoApp {
public:
    void* GetControlledCreatureArea();
};

class LodManager {
public:
    char pad0[0x10];
    __m128 origin;
    bool UpdateOrigin();
};

// FUNCTION: 0x006170B0
bool LodManager::UpdateOrigin()
{
    bool result = false;
    void* area = ((CClientExoApp*)g_clientExoApp)->GetControlledCreatureArea();
    if (area != 0) {
        char* creature = *(char**)((char*)area + 0x658);
        if (creature != 0) {
            origin = *(__m128*)(creature + 0x550);
            result = true;
        }
    }
    return result;
}
