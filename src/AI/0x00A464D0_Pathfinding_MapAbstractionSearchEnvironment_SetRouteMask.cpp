void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int proxy;
    T* first; T* last; T* end;
    void resize(unsigned int n, unsigned int val);
    unsigned int size() const;
    T& operator[](unsigned int i) {
        if (!(i < (unsigned int)(first == 0 ? 0 : last - first))) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace Pathfinding {
class MapAbstraction {
public:
    unsigned int GetMaskWordCount();
};

class SearchEnvironment {
public:
    virtual ~SearchEnvironment();
    virtual void GetSuccessors() = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool wide;
};

class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors();
    virtual void Cost();
    virtual bool IsDoorCell(unsigned int node);

    void SetRouteMask(std::vector<unsigned int>* route);

    MapAbstraction* abstraction;
    void* grid;
    std::vector<unsigned int> routeMask;
};
}

// FUNCTION: 0x00A464D0
void Pathfinding::MapAbstractionSearchEnvironment::SetRouteMask(std::vector<unsigned int>* route)
{
    std::vector<unsigned int>* mask = &routeMask;
    mask->resize(0, 0);
    unsigned int words = abstraction->GetMaskWordCount();
    mask->resize(words, 0);
    unsigned int i = 0;
    if (route->size() > 0) {
        do {
            unsigned short node = (unsigned short)((*route)[i] >> 16);
            unsigned int* p = &(*mask)[node];
            unsigned int bit = 1u << (unsigned char)(*route)[i];
            i = i + 1;
            *p = *p | bit;
        } while (i < route->size());
    }
}
