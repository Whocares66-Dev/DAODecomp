void operator delete(void* p);

namespace Pathfinding {
struct MapAbstraction {
    void Free();
};

class Grid {
public:
    char pad0[0x3c];
    unsigned char* cells;
    short* heights;
    unsigned char* soundData;
    unsigned char* lightSubsets8;
    unsigned short* lightSubsets16;
    int lightSubsetShift;
    MapAbstraction* abstraction;
    bool ownsArrays;
    ~Grid();
};
}

// FUNCTION: 0x00A49800
Pathfinding::Grid::~Grid()
{
    if (ownsArrays) {
        if (soundData) {
            ::operator delete(soundData);
            soundData = 0;
        }
        if (lightSubsets8) {
            ::operator delete(lightSubsets8);
            lightSubsets8 = 0;
        }
        if (lightSubsets16) {
            ::operator delete(lightSubsets16);
            lightSubsets16 = 0;
        }
        if (heights) {
            ::operator delete(heights);
            heights = 0;
        }
        if (cells) {
            ::operator delete(cells);
            cells = 0;
        }
    }
    MapAbstraction* p = abstraction;
    if (p) {
        p->Free();
        ::operator delete(p);
        abstraction = 0;
    }
}
