void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* proxy;
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    void _Tidy() throw();
    vector& operator=(const vector& other);
    unsigned size() const { return first == 0 ? 0 : last-first; }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); T* p = first; return p[i]; }
    ~vector() { _Tidy(); }
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
struct Grid {
    int pad[8];
    int width;
    int height;
};

struct FloodBits {
    int bitCount;
    std::vector<unsigned int> words;
    FloodBits() : bitCount(0) {}
};

class MapAbstraction {
public:
    int blockSize;
    int blockColumns;
    int blockRows;
    int wrapIndex;
    std::vector<void*> blocks;
    std::vector<unsigned char> memory;
    Grid* grid;
    FloodBits floodVisited;
    std::vector<int> savedPlaces;
    std::vector<int> savedSuperPlaces;
    MapAbstraction(Grid* grid, int sectorSize, const std::vector<void*>& sectors, const std::vector<unsigned char>& memory);
};
}

// FUNCTION: 0x00A4A540
Pathfinding::MapAbstraction::MapAbstraction(Grid* g, int sectorSize, const std::vector<void*>& sectors, const std::vector<unsigned char>& mem)
    : blockSize(sectorSize), grid((Grid*)g)
{
    blockColumns = (((Grid*)g)->width - 1 + sectorSize) / sectorSize;
    blockRows = (((Grid*)g)->height - 1 + sectorSize) / sectorSize;
    blocks.operator=(sectors);
    memory.operator=(mem);
    wrapIndex = 0x7fffffff;
    for (unsigned i = 1; i < blocks.size(); ++i) {
        void** current = &blocks[i];
        if ((unsigned short)(unsigned)*current < (unsigned short)(unsigned)blocks[i - 1]) {
            wrapIndex = i;
            break;
        }
    }
}

