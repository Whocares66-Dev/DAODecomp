namespace Pathfinding {

class AbstractSearch {
public:
    AbstractSearch();
    ~AbstractSearch();
    char pad0[0x64];
};

class FineSearch {
public:
    FineSearch();
    char pad0[0x58];
};

class Pathfinder {
public:
    Pathfinder();
    AbstractSearch abstractSearch;
    FineSearch fineSearch;
    int unkBc;
    unsigned char moverClass;
    float moverSize;
    float smoothingSize;
    void* timer;
    float timeLimit;
    int unkD4;
    void* areaGrid;
    static float s_pathSmoothingSize;
};

}

// FUNCTION: 0x00A4E3A0
Pathfinding::Pathfinder::Pathfinder()
{
    smoothingSize = s_pathSmoothingSize;
    unkBc = 0;
    moverClass = 0;
    timeLimit = 0.0f;
    timer = 0;
    areaGrid = 0;
}
