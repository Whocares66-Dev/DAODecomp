namespace Pathfinding {

struct SearchState {
    int pad0[0x1d];
    int begin;
    int end;
    char pad1[16];
    char done;
};

struct PathSearch {
    char pad0[1];
    char flag1;
    char pad1[0x2e];
    int unk30;
    int pad2[2];
    int unk3C;
};

class Pathfinder {
public:
    static bool __stdcall IsSmoothingDone(PathSearch* pathSearch, SearchState** pathSearchHolder);
};

}

__forceinline int SmoothingCount(Pathfinding::SearchState* st) {
    int begin = st->begin;
    int n = begin;
    if (begin != 0) {
        n = (st->end - begin) / 12;
    }
    return n - 1;
}

// FUNCTION: 0x00A4C4A0
bool __stdcall Pathfinding::Pathfinder::IsSmoothingDone(PathSearch* pathSearch, SearchState** pathSearchHolder) {
    if (pathSearch->flag1 != 0) {
        SearchState* st = *pathSearchHolder;
        if (st->done == 0) {
            int n = *(volatile int*)&st->begin;
            if (n == 0) n = 0; else n = (st->end - n) / 12;
            if (pathSearch->unk30 >= n - 1) {
                n = *(volatile int*)&st->begin;
                if (n == 0) n = 0; else n = (st->end - n) / 12;
                if (pathSearch->unk3C >= n - 1) {
                    return true;
                }
            }
        } else {
            return true;
        }
    }
    return false;
}
