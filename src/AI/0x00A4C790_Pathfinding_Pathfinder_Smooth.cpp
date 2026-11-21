// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00A4C090 Pathfinding::OctileDistance2D cannot be right as a free function for this call: all 260 bytes match when declared as a Pathfinder member, including mov ecx, ebx before the call and two stack arguments; the checker requires the namespace free function. Score 4, only reference at +0x89 differs. The namespace free stdcall declaration previously lost the ecx setup. Distance2D name is now accepted.
#include "Pathfinding/Path.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



class Pathfinder {
public:
    float Distance2D(float* a, float* b);
    float OctileDistance2D(float* a, float* b);
    int Collapse(void* path, int first, int last);
    int Smooth(void* path, int first, int last);
    char pad0[0xDC];
};

}

// FUNCTION: 0x00A4C790
int Pathfinding::Pathfinder::Smooth(void* path, int first, int last)
{
    if (last - first < 2) {
        return 0;
    }
    Pathfinding::Path* p = (Pathfinding::Path*)path;
    float d = Distance2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(first + 1));
    for (int i = first + 2; i <= last; ++i) {
        d = d + Distance2D((float*)p->GetWaypoint(i - 1), (float*)p->GetWaypoint(i));
        float direct = OctileDistance2D((float*)p->GetWaypoint(first), (float*)p->GetWaypoint(i));
        if (d + 0.25 < direct || !(d - 0.25 <= direct)) {
            int c = Collapse(path, first, i);
            return Smooth(path, i - c, last - c) + c;
        }
    }
    return Collapse(path, first, last);
}
