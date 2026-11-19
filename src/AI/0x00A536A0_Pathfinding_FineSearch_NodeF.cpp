namespace Pathfinding {
class FineSearch {
public:
    FineSearch();
    char pad0[0x58];
    float NodeF();
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A536A0
float FineSearch::NodeF()
{
    unsigned v = *(unsigned*)this;
    unsigned hi = (v >> 13) & 0x1fff;
    unsigned lo = v & 0x1fff;
    float a = (float)hi * 0.5;
    float b = (float)lo * 0.5;
    return a + b;
}
