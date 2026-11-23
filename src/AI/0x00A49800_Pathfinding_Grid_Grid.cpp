#include "Pathfinding/MapAbstraction.h"  // verified class header (tools/adopt.py)
void operator delete(void* p);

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
