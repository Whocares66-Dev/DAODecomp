#pragma once
#include <vector>
#include <utility>
namespace std {
template<> void vector<unsigned int, allocator<unsigned int> >::resize(unsigned int, unsigned int);
template<> unsigned int vector<unsigned int, allocator<unsigned int> >::size() const;
template<> inline bool vector<unsigned int, allocator<unsigned int> >::empty() const {
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst) == 0;
}
template<> inline unsigned int& vector<unsigned int, allocator<unsigned int> >::operator[](unsigned int i) {
    if (!(i < (unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst))) _invalid_parameter_noinfo();
    return _Myfirst[i];
}
template<> inline void vector<unsigned int, allocator<unsigned int> >::push_back(const unsigned int& val) {
    if ((unsigned int)(_Myfirst == 0 ? 0 : _Mylast - _Myfirst) < capacity())
        _Mylast = _Ufill(_Mylast, 1, val);
    else
        insert(end(), val);
}
template<> inline vector<unsigned int, allocator<unsigned int> >::~vector() {
    if (_Myfirst != 0) ::operator delete(_Myfirst);
    _Myfirst = 0; _Mylast = 0; _Myend = 0;
}
}
namespace Pathfinding {
class MapAbstraction {
public:
    int unk0, width, height, unkC, unk10;
    unsigned int *unk14, *unk18;
    __forceinline bool IsRoot() { return (unk14 == 0 ? 0 : unk18 - unk14) == height * width; }
    void EntranceCell(int, int, int*, int*);
    int EntranceCount(int);
    void Neighbours(int, int, std::vector<std::pair<unsigned short, unsigned short> >*);
    int ParentEntrance(int, int);
    int ParentBlock(int);
    unsigned int GetMaskWordCount();
};
class Grid {
public:
    unsigned char CellKind(int, int);
    int CellCounter(int, int);
    int CellRingCounter(int, int);
    bool CanStepOnto(unsigned int, unsigned int);
};
class SearchEnvironment {
public:
    SearchEnvironment() : wide(false) {}
    virtual ~SearchEnvironment() {}
    virtual void GetSuccessors(unsigned int, std::vector<unsigned int>*) = 0;
    virtual float Cost(unsigned int, unsigned int, unsigned int) = 0;
    virtual bool IsDoorCell(unsigned int) = 0;
    bool wide;
};
class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    MapAbstractionSearchEnvironment(void* abstraction, void* grid);
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors(unsigned int node, std::vector<unsigned int>* out);
    virtual float Cost(unsigned int, unsigned int, unsigned int);
    virtual bool IsDoorCell(unsigned int);
    void SetRouteMask(std::vector<unsigned int>* route);
    MapAbstraction* abstraction;
    Grid* grid;
    std::vector<unsigned int> routeMask;
};
}


