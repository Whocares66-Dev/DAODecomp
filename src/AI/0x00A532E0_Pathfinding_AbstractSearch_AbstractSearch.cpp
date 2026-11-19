namespace std {
template<class T>
class vector {
public:
    vector() : first(0), last(0), end(0) {}
    void FUN_0072C730(int n);
    void _Tidy();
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
    AStarSearch();
    char pad0[0x50];
};

class Guard {
public:
    Guard() {}
    ~Guard();
};

class AbstractSearch : public AStarSearch {
public:
    AbstractSearch();
    Guard unk50;
    std::vector<unsigned int> neighbours;
};
}

// FUNCTION: 0x00A532E0
Pathfinding::AbstractSearch::AbstractSearch()
    : AStarSearch()
{
    neighbours.FUN_0072C730(0x10);
}
