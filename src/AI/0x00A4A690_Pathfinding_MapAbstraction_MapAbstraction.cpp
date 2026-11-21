#include <string.h>

namespace ECMemory {
void __cdecl operator_delete(void *p);
}

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class _Vector_val {
protected:
    int _Alval;
};

template<class T> class vector : public _Vector_val<T> {
public:
    T* first;
    T* last;
    T* end;
    bool _Buy(unsigned int cap) {
        first = 0; last = 0; end = 0;
        if (cap == 0) return false;
        return true;
    }
    vector() { _Buy(0); }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
    void resize(unsigned int n) { resize(n, T()); }
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return (*(first + i));
    }
};
}

namespace Pathfinding {
struct Grid {
    int pad0[8];
    int width;
    int height;
};

struct FloodBits {
    int bitCount;
    std::vector<unsigned int> words;
    FloodBits() : bitCount(0) {}
};

struct Block {
    unsigned short offset;
    unsigned short unk;
};

class MapAbstraction {
public:
    int blockSize;
    int blockColumns;
    int blockRows;
    int wrapIndex;
    std::vector<Block> blocks;
    std::vector<unsigned char> memory;
    const Grid* grid;
    int floodBitCount;
    std::vector<unsigned int> floodWords;
    std::vector<int> savedPlaces;
    std::vector<int> savedSuperPlaces;
    MapAbstraction(const Grid* g, int bs, const Block* b, unsigned int n, const unsigned char* m, unsigned int mn);
};
}

// FUNCTION: 0x00A4A690
Pathfinding::MapAbstraction::MapAbstraction(const Grid* g, int bs, const Block* b, unsigned int n, const unsigned char* m, unsigned int mn)
    : blockSize(bs), grid(g), floodBitCount(0)
{
    blockColumns = (g->width + bs - 1) / bs;
    blockRows = (g->height + bs - 1) / bs;
    blocks.resize(n);
    memcpy(&blocks[0], b, n * sizeof(Block));
    memory.resize(mn);
    memcpy(&memory[0], m, mn);
    wrapIndex = 0x7fffffff;
    for (unsigned int i = 1; i < blocks.size(); ++i) {
        if (blocks[i].offset < blocks[i - 1].offset) {
            wrapIndex = i;
            break;
        }
    }
}
