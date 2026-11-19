namespace Core {
template<class K, class V> V __stdcall MapFindValue(const K& key);
}

namespace std {
template<class T> struct vector {
    int proxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return (_Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst)); }
};
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    int pad0[0x14 / 4];
    void* followedObject;
    unsigned int GetNodeCount(unsigned int hookId);
};
}

// FUNCTION: 0x00562E10
unsigned int GraphicsStructures::CrustHookMap::GetNodeCount(unsigned int hookId)
{
    unsigned int count = 0;
    std::vector<void*>* nodes = *(std::vector<void*>**)Core::MapFindValue<unsigned int, void*>(hookId);
    if (nodes != 0)
        count = nodes->size();
    return count;
}
