namespace Pathfinding {
class FineSearch {
public:
    float NodeF();
    char pad0[0x58];
    static bool __stdcall HeapNodeWorse(unsigned int* a, unsigned int* b);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A53700
bool __stdcall FineSearch::HeapNodeWorse(unsigned int* a, unsigned int* b)
{
    float fVar1 = (float)(*a & 0x1fff) * 0.5;
    float fVar2 = (float)(*b & 0x1fff) * 0.5;
    float ha = (float)(*a >> 13 & 0x1fff) * 0.5;
    float fVar5 = ha + fVar1;
    float hb = (float)(*b >> 13 & 0x1fff) * 0.5;
    float fVar3 = hb + fVar2;
    if (fVar5 > fVar3 + 0.0010000000474974513)
        return true;
    fVar5 = ((FineSearch*)a)->NodeF();
    fVar3 = ((FineSearch*)b)->NodeF();
    if (!(fVar5 + 9.999999974752427e-07 < fVar3)) {
        if (fVar5 - 9.999999974752427e-07 <= fVar3) {
            return fVar1 < fVar2 - 0.0010000000474974513;
        }
    }
    return false;
}


