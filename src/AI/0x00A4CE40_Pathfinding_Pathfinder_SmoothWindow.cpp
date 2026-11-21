namespace Pathfinding {

struct Path {
    int pad0[0x1d];
    int unk74;
    int unk78;
};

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
    int n = path->unk74;
    if (n != 0) {
        n = (path->unk78 - n) / 12;
    }
    int first = s->unk30;
    int last = first + 10;
    if (last >= n - 1) {
        int c = *(volatile int*)&path->unk74;
        if (c != 0) {
            c = (path->unk78 - c) / 12;
        }
        last = c - 1;
    }
    s->unk34 = s->unk30 = last - Smooth(path, first, last);
    s->unk38 = -1.0f;
    s->unk3C = s->unk3C < s->unk30 ? s->unk3C : s->unk30;
    return 3;
}
