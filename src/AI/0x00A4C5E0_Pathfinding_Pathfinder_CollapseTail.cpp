namespace Pathfinding {
class Pathfinder {
public:
    int Collapse(void* path, int first, int last);
    int CollapseTail(void* pathSearch, void* pathSearchHolder);
};
}

// FUNCTION: 0x00A4C5E0
int Pathfinding::Pathfinder::CollapseTail(void* pathSearch, void* pathSearchHolder)
{
    int* ps = (int*)pathSearch;
    int r = Collapse(*(void**)pathSearchHolder, ps[0x30 / 4], ps[0x34 / 4]);
    ps[0x34 / 4] = ps[0x34 / 4] - r;
    int v = ps[0x34 / 4];
    ps[0x30 / 4] = v;
    ps[0x3c / 4] = (ps[0x3c / 4] < v) ? ps[0x3c / 4] : v;
    return 3;
}
