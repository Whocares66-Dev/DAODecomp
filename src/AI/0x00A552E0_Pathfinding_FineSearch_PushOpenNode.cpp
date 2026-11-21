namespace Pathfinding {
struct NodeBits { unsigned g:13; unsigned h:13; unsigned direction:4; unsigned state:2; };
class NodeWordTable {
public:
    unsigned* NodeWordRef(unsigned idx);
};

class SearchEnvironment {
public:
    virtual ~SearchEnvironment();
    virtual void GetSuccessors(unsigned node, void* outNodes);
    virtual float Cost(unsigned a, unsigned b, unsigned c);
};

class FineSearch : public NodeWordTable {
public:
    char pad0[0x28 - sizeof(NodeWordTable)];
    int* first;   // +0x28
    int* last;    // +0x2c
    char pad1[0x40 - 0x30];
    unsigned keptNode;  // +0x40
    float keptH;        // +0x44
    void HeapPush(unsigned node, unsigned* w);
    void PushOpenNode(unsigned parent, unsigned node, SearchEnvironment* cost, unsigned goal);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A552E0
void FineSearch::PushOpenNode(unsigned parent, unsigned node, SearchEnvironment* cost, unsigned goal)
{
    unsigned n = node;
    FineSearch* self = this;
    unsigned* parentW = self->NodeWordRef(parent);
    unsigned* w = self->NodeWordRef(n);
    float h = cost->Cost(n, goal, goal);
    unsigned code = ((((n >> 16) - (parent >> 16)) * 3 - (parent & 0xffff)) + 4 + n) << 26;
    ((NodeBits*)w)->direction = code >> 26;
    float turn;
    unsigned pc = ((NodeBits*)parentW)->direction;
    unsigned nc = ((NodeBits*)w)->direction;
    unsigned bend = nc;
    if (pc == nc)
        bend = 0;
    else if (!pc)
        bend = pc;
    turn = bend == 0 ? 0.0f : 1.0f;
    unsigned gp = *parentW & 0x1fff;
    float gh = (float)gp * 0.5f;
    float c = cost->Cost(parent, n, goal);
    float g = c + gh + turn;
    unsigned gq = (unsigned)(g * 2.0f);
    if (gq >= 0x1000) gq = 0xfff;
    ((NodeBits*)w)->g = gq;
    unsigned hq = (unsigned)(h * 2.0f);
    if (hq >= 0x1000) hq = 0xfff;
    *w = ((hq & 0x1fff) | 0xfffe0000) << 13 | (*w & 0xfc001fff);
    self->HeapPush(n, w);
    if (h < self->keptH) { self->keptNode = n; self->keptH = h; }
}
