namespace ECMemory {
void operator_delete(void* p) throw();
}

namespace std {
template<class T>
class vector {
public:
    void _Tidy() {
        if (first != 0) {
            ECMemory::operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Pathfinding {

class AStarSearch {
public:
    ~AStarSearch() throw();
    char pad0[0x50];
};

class AbstractSearch : public AStarSearch {
public:
    int unk50;
    std::vector<unsigned int> neighbours;
};

class FineSearchBase {
public:
    ~FineSearchBase();
    int pad0[0x12];
};

class FineSearch : public FineSearchBase {
public:
    std::vector<unsigned> successors;
};

class Pathfinder {
public:
    ~Pathfinder();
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
};

}

// FUNCTION: 0x00A4E120
Pathfinding::Pathfinder::~Pathfinder() {
}
