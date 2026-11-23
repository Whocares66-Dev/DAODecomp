#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)
class RelaxEnv {
public:
    virtual void v0();
    virtual void v1();
    virtual float v2(unsigned a, unsigned b, unsigned c);
};

struct NodeRef {
    unsigned* w;
    float G() const { return (float)(*w & 0x1fff) * 0.5; }
    void Set(unsigned g, unsigned dir) { *w = ((dir << 26) & 0x3c000000) | (g & 0x1fff) | (*w & 0xc3ffe000); }
};

namespace Pathfinding {
class FineSearch : public NodeWordTable {
public:
    FineSearch();
    char pad0[0x58];
    void SiftUpNode(unsigned idx);
    void RelaxOpenNode(unsigned p1, unsigned p2, RelaxEnv* env, unsigned p4);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A55480
void Pathfinding::FineSearch::RelaxOpenNode(unsigned p1, unsigned p2, RelaxEnv* env, unsigned p4)
{
    NodeRef a;
    a.w = &NodeWordRef(p1);
    NodeRef b;
    b.w = &NodeWordRef(p2);
    float half = a.G();
    float fVar1 = half + env->v2(p1, p2, p4);
    float bhalf = b.G();
    if (bhalf > fVar1) {
        unsigned uVar3 = (unsigned)(fVar1 + fVar1);
        if (uVar3 >= 0x1000) {
            uVar3 = 0xfff;
        }
        b.Set(uVar3, (((p2 >> 0x10) - (p1 >> 0x10)) * 3 - (p1 & 0xffff)) + 4 + p2);
        SiftUpNode(p2);
    }
}
