// This executable's find returns an iterator plus a success flag, unlike VC8 _Hash::find.
#include <string>
#include <list>
#include <utility>
namespace stdext {
template<class K, class V> class hash_map {
public:
    typedef std::list<std::pair<const K,V> > List;
    typedef typename List::iterator iterator;
    int unk0;
    List _List;
    __declspec(noalias) iterator lower_bound(const K& key);
    std::pair<iterator,bool> find(const K& key);
};
}
// FUNCTION: 0x00506730
std::pair<stdext::hash_map<unsigned int,std::wstring>::iterator,bool>
stdext::hash_map<unsigned int,std::wstring>::find(const unsigned int& key)
{
    std::pair<iterator,bool> result;
    iterator where = lower_bound(key);
    if (where != _List.end()) {
        result.second = true;
        result.first = where;
    }
    return result;
}

