namespace std {
template<class T> struct vector {
    int proxy;
    T* first; T* last; T* end;
    vector() : first(0), last(0), end(0) { _Buy(0); }
    void _Xlen() const;
    bool _Buy(unsigned int cap)
    {
        first = 0; last = 0; end = 0;
        if (cap == 0) return false;
        else if (cap > 0x3fffffff) _Xlen();
        return true;
    }
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace Pathfinding {
class SearchEnvironment {
public:
    SearchEnvironment() : wide(false) {}
    virtual ~SearchEnvironment();
    virtual void GetSuccessors() = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool wide;
};

class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapAbstractionSearchEnvironment(void* abstraction, void* grid);
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors();
    virtual void Cost();
    virtual bool IsDoorCell(unsigned int node);

    void* abstraction;
    void* grid;
    std::vector<unsigned int> routeMask;
};
}

// FUNCTION: 0x00A45E40
Pathfinding::MapAbstractionSearchEnvironment::MapAbstractionSearchEnvironment(void* abstraction, void* grid)
    : abstraction(abstraction), grid(grid)
{
}
