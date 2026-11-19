// Candidate for 0x00A477B0 Pathfinding::PathBase::~PathBase.

namespace ECMemory {
void operator_delete(void* p);
}

namespace Pathfinding {
struct PathVec {
    void* first;
    void* last;
    void* end;
    __forceinline void Tidy() {
        if (first != 0) {
            ECMemory::operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

class PathBase {
public:
    int pad0[2];
    PathVec vecA;
    int unk14;
    PathVec vecB;
    ~PathBase();
};
}

// FUNCTION: 0x00A477B0
Pathfinding::PathBase::~PathBase()
{
    vecB.Tidy();
    vecA.Tidy();
}
