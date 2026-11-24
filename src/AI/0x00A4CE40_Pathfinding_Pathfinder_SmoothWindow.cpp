#include "Pathfinding/Path.h"
namespace Pathfinding {

struct PathSearch {
    int pad0[12];
    int unk30;
    int unk34;
    float unk38;
    int unk3C;
};

class Pathfinder {
public:
    int SmoothWindow(PathSearch* s, Path** holder);
    int Smooth(Path* path, int first, int last);
};

}


// FUNCTION: 0x00A4CE40
int Pathfinding::Pathfinder::SmoothWindow(PathSearch* s, Path** holder) {
    Pathfinding::Path* path = *holder;
    int n = (int)path->waypoints.RawFirst();
    if (n != 0) {
        n = ((int)path->waypoints.RawLast() - n) / 12;
    }
    int first = s->unk30;
    int last = first + 10;
    if (last >= n - 1) {
        int c = *(volatile int*)((char*)&path->waypoints + 4);  // the first word, re-read through a volatile access
        if (c != 0) {
            c = ((int)path->waypoints.RawLast() - c) / 12;
        }
        last = c - 1;
    }
    s->unk34 = s->unk30 = last - Smooth(path, first, last);
    s->unk38 = -1.0f;
    s->unk3C = s->unk3C < s->unk30 ? s->unk3C : s->unk30;
    return 3;
}
