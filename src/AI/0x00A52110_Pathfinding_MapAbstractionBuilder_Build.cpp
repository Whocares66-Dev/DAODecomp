void __cdecl _invalid_parameter_noinfo();
namespace ECMemory { void operator_delete(void*) throw(); }
namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    vector(const vector& other) : first(0), last(0), end(0) { if (other.first) copy(other); }
    void copy(const vector&);
    ~vector() throw() { if (first) ECMemory::operator_delete(first); first=0; last=0; end=0; }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    void resize(unsigned int n, T v);
};
}

class Grid {
public:
    int pad0[8];
    int w20;
    int w24;
};

namespace Pathfinding {
class MapAbstraction {
    char pad[0x68];
public:
    MapAbstraction(Grid* grid, int sectorSize, const std::vector<void*>& sectors, const std::vector<unsigned char>& memory);
};

class MapAbstractionBuilder {
public:
    struct EdgeRecord { int a, b, c, d; };
    char pad0[0x10];
    std::vector<std::vector<int> > cellsA;
    std::vector<std::vector<EdgeRecord> > cellsB;
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    Grid* gridPtr;
    void EncodeFirstLevel(void* blockTable, void* bytes);
    void CountEntrancesPerBlock();
    void ConnectAllBlocks();
    void BuildSuperLevelFromComponents(void* a, void* b);
    void* Build();
};
}

void __cdecl _invalid_parameter_noinfo();
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
int __cdecl memmove_s(void* dst, size_t dstSize, const void* src, size_t count);

using namespace Pathfinding;

// FUNCTION: 0x00A52110
void* MapAbstractionBuilder::Build()
{
    Grid* g = gridPtr;
    int h24 = g->w24;
    int h20 = g->w20;
    int bs = blockSide;
    int y = (bs + h24 - 1) / bs;
    int x = (bs + h20 - 1) / bs;
    blocksY = y;
    blocksX = x;
    int n = blocksX * blocksY;
    cellsA.resize(n, std::vector<int>());
    n = blocksX * blocksY;
    cellsB.resize(n, std::vector<EdgeRecord>());
    unsigned int i = 0;
    unsigned int off = 0;
    for (; i < cellsA.size(); ) {
        std::vector<int>* e = &cellsA[i];
        int* src = e->last;
        if (e->first > src)
            _invalid_parameter_noinfo();
        int* dst = e->first;
        if (e->first > e->last)
            _invalid_parameter_noinfo();
        if (dst != src) {
            int n = e->last - src;
            int* finish = dst + n;
            if (n > 0)
                memmove_s(dst, n * sizeof(int), src, n * sizeof(int));
            e->last = finish;
        }
        cellsA[i].resize(blockArea, 0);
        ++i;
        off += 0x10;
    }
    CountEntrancesPerBlock();
    ConnectAllBlocks();
    std::vector<void*> v38;
    std::vector<unsigned char> v24;
    EncodeFirstLevel(&v38, &v24);
    BuildSuperLevelFromComponents(&v38, &v24);
    return new MapAbstraction(gridPtr, blockSide, v38, v24);
}
