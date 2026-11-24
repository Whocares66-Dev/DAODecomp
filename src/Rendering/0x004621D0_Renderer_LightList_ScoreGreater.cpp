#include "Stub.h"
// Candidate for 0x004621D0 Renderer::LightList::ScoreGreater.


namespace Renderer {
class LightList {
public:
    static bool __cdecl ScoreGreater(void* a, void* b);
};
}

// FUNCTION: 0x004621D0
bool __cdecl Renderer::LightList::ScoreGreater(void* a, void* b) {
    double fVar1;
    char* p = ((char*)(((Stub*)a)->GetDword_0x0()));
    fVar1 = *(float*)(*(char**)(p + 0x18) + 0x184);
    p = ((char*)(((Stub*)b)->GetDword_0x0()));
    if (*(float*)(*(char**)(p + 0x18) + 0x184) < fVar1) {
        return true;
    }
    return false;
}
