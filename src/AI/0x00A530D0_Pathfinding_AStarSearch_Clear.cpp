namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void resize(unsigned int count, T value);
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    void clear();
};
}

namespace Pathfinding {
class AStarSearch {
public:
    std::vector<void*> pad0;
    stdext::hash_map<unsigned int, void*> nodes;
    void Clear();
};
}

// FUNCTION: 0x00A530D0
void Pathfinding::AStarSearch::Clear()
{
    this->pad0.resize(0, (void*)0);
    this->nodes.clear();
}
