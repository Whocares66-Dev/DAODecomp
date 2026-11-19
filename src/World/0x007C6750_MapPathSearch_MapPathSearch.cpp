namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class MapObject;

class MapPathSearch {
public:
    MapObject* map;
    std::vector<unsigned int> resultTrails;
    std::vector<unsigned int> open;
    std::vector<unsigned int> closed;
    std::vector<unsigned int> cost;
    std::vector<unsigned int> predecessor;
    std::vector<unsigned int> reachedByTrail;

    ~MapPathSearch();
};

// FUNCTION: 0x007C6750
MapPathSearch::~MapPathSearch() {
}
