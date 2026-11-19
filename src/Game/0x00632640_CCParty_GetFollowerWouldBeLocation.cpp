#include <windows.h>
#include <xmmintrin.h>

class PartyFollow {
public:
    float* WouldBeLocation(float* out, void* follower, void* leader, unsigned int slot, int arrival);
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x22c / 4];
    PartyFollow* partyFollow;
    unsigned int GetFollowerSlot(unsigned int a, unsigned int b);
    bool GetFollowerWouldBeLocation(unsigned int a, unsigned int b, float* out);
};

struct __declspec(align(16)) WouldBeVec4 {
    float f[4];
};

// FUNCTION: 0x00632640
bool CCParty::GetFollowerWouldBeLocation(unsigned int a, unsigned int b, float* out)
{
    if (a != b) {
        unsigned int slot = GetFollowerSlot(a, b);
        void* follower = g_clientExoApp->GetCreatureById(a);
        void* leader = g_clientExoApp->GetCreatureById(b);
        WouldBeVec4 local;
        float* r = this->partyFollow->WouldBeLocation((float*)&local, follower, leader, slot, 0);
        *(__m128*)out = *(__m128*)r;
        return true;
    }
    return false;
}
