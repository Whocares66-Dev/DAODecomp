namespace ECMemory {
void __cdecl operator_delete(void *p);
}

namespace Pathfinding {
struct Block3 {
    int* first;
    int* last;
    int* end;
    void Tidy() {
        if (first != 0) {
            ECMemory::operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};

class MapAbstraction {
public:
    int pad0[5];
    Block3 v14;
    int pad1;
    Block3 v24;
    int pad2;
    int unk34;
    int pad3;
    Block3 v3C;
    int pad4;
    Block3 v4C;
    int pad5;
    Block3 v5C;
    void Free();
};
}

// FUNCTION: 0x00A49730
void Pathfinding::MapAbstraction::Free()
{
    v5C.Tidy();
    v4C.Tidy();
    unk34 = 0;
    v3C.Tidy();
    v24.Tidy();
    v14.Tidy();
}
