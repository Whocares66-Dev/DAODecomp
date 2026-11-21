#include <vector>
template<> void std::vector<unsigned int>::resize(unsigned int);
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if(i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    __forceinline void ClearElements() { for(unsigned int i=0; i<size(); ++i) (*this)[i]=0; }
};
template<class T> T ECDynArray<T>::s_default;
}
class Stub { public: void* GetAddress_0xC(); };
class MapObject { public: int pad0[0xd0/4]; Stub locations; };
class MapPathSearch {
public:
    MapObject* map;
    ECBase::ECDynArray<unsigned int> resultTrails,open,closed,cost,predecessor,reachedByTrail;
    void Initialize(unsigned int startIndex);
};
// FUNCTION: 0x007C6F00
void MapPathSearch::Initialize(unsigned int startIndex) {
    unsigned int n=((std::vector<unsigned int>*)map->locations.GetAddress_0xC())->size();
    open.resize(n);
    for(unsigned int i=0;i<open.size();++i) open[i]=0;
    closed.resize(n);
    for(unsigned int j=0;j<closed.size();++j) closed[j]=0;
    cost.resize(n);
    predecessor.resize(n);
    reachedByTrail.resize(n);
    cost[startIndex]=0;
    open[startIndex]=1;
}



