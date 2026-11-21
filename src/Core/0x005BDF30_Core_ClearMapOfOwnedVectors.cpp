#include <map>
#include <vector>

typedef std::map<int, std::vector<void*>*> OwnedVectorMap;
typedef OwnedVectorMap::_Mybase OwnedVectorTree;
template<> void OwnedVectorTree::_Erase(_Nodeptr);
template<> void std::vector<void*>::_Tidy();

class Core : public OwnedVectorMap {
public:
    template<class T> void ClearMapOfOwnedVectors();
};

// FUNCTION: 0x005BDF30
template<class T> void Core::ClearMapOfOwnedVectors()
{
    for (iterator it = begin(); it != end(); ++it) {
        delete it->second;
    }
    clear();
}
template void Core::ClearMapOfOwnedVectors<int>();
