void __cdecl operator delete(void*);

namespace std {
template<class T> struct allocator {};
template<class T, class A = allocator<T> > struct vector {
    A alloc;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector() throw() {
        if (_Myfirst != 0)
            ::operator delete(_Myfirst);
        _Myfirst = 0;
        _Mylast = 0;
        _Myend = 0;
    }
};
}

namespace Pathfinding {
class MapAbstraction;
class Grid;
class SearchEnvironment {
public:
    virtual ~SearchEnvironment() {}
    virtual void GetSuccessors() = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
};

class __declspec(novtable) MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors();
    virtual void Cost();
    virtual bool IsDoorCell(unsigned int node);
    bool wide;
    MapAbstraction* abstraction;
    Grid* grid;
    std::vector<unsigned int> routeMask;
};
}

// FUNCTION: 0x00A45EA0
Pathfinding::MapAbstractionSearchEnvironment::~MapAbstractionSearchEnvironment()
{
}
