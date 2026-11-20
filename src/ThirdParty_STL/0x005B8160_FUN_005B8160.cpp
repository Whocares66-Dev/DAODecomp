namespace std {
class wstring { int pad[7]; };
template<class K, class V> struct map {
    void erase(void* out, void* first, void* second);
};
}

struct WStringMapIterator {
    void* first;
    void* second;
    unsigned char valid;
};

template<class T> class WStringMap {
public:
    void Erase(WStringMapIterator* it);
};

// FUNCTION: 0x005B8160
 template<class T> void WStringMap<T>::Erase(WStringMapIterator* it)
{
    if (it->valid) {
        int local[2];
        ((std::map<std::wstring, T>*)this)->erase(local, it->first, it->second);
        it->valid = 0;
    }
}
template void WStringMap<void*>::Erase(WStringMapIterator*);


