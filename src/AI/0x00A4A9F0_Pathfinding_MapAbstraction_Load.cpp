namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    void* MakeListReader(void* valueRef, void* result);
    void* ReadList(void* valueRef, void* field);
    unsigned int ReadDword(void* field, unsigned int* out);
};
}

namespace Pathfinding {
struct ListRef {
    union { unsigned int* ptr; unsigned int count; };
    int index;
    int pad[2];
};

class Grid;
class MapAbstraction {
public:
    int pad0[26];
    MapAbstraction(Grid* grid, int sectorSize, void* const* blocks, unsigned int blockCount, const unsigned char* memory, unsigned int memorySize);
    static MapAbstraction* Load(Gff4::StructReader* sr, Grid* param2);
};
}

// FUNCTION: 0x00A4A9F0
Pathfinding::MapAbstraction* Pathfinding::MapAbstraction::Load(Gff4::StructReader* sr, Grid* param2)
{
    unsigned int count;
    ListRef a;
    int bufA[4];
    int bufB[4];
    sr->MakeListReader(&a, sr->GetTemplateView(bufA)->FindFieldById(0xc18));
    if (a.ptr) {
        int off = a.index;
        if (off != -1) {
            unsigned int* __restrict base = a.ptr;
            sr->ReadList(&a, sr->GetTemplateView(bufA)->FindFieldById(0xc17));
            if (a.ptr != 0) {
                unsigned int* res = a.ptr;
                unsigned int* after = (unsigned int*)((char*)base + off + 4);
                unsigned int value = *(unsigned int*)((char*)base + off);
                a.count = *res;
                unsigned int* next = res + 1;
                {
                    unsigned int dw = 0x10;
                    void* field = sr->GetTemplateView(bufB)->FindFieldById(0xc16);
                    count = sr->ReadDword(field, &dw);
                }
                return new MapAbstraction(param2, count, (void* const*)next, a.count, (const unsigned char*)after, value);
            }
        }
    }
    return 0;
}
