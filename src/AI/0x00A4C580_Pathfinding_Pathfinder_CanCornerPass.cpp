namespace Pathfinding {

struct PathSearchData {
    char pad0[0x70];
    int range[3];
};

class Pathfinder {
public:
    int pad0[0x0c];
    int unk30;
    int pad1[4];
    int unk44;
    static int __stdcall CanCornerPass(Pathfinder* self, PathSearchData** data);
};

}

// FUNCTION: 0x00A4C580
int __stdcall Pathfinding::Pathfinder::CanCornerPass(Pathfinder* self, PathSearchData** data)
{
    if (self->unk30 - self->unk44 <= 2) {
        PathSearchData* d = *data;
        int* r = d->range;
        int first = r[1];
        int n;
        if (first == 0) {
            n = 0;
        } else {
            n = (r[2] - first) / 12;
        }
        if (self->unk30 < n - 1) {
            return 0;
        }
    }
    return 1;
}
