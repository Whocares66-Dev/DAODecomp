// Candidate for 0x0051F4F0 Core::MapFindValue<unsigned int,void*>.

namespace std {
template<class K, class V> struct map {
    int* find(int* out, K key);
};
}

void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class K, class V> void* MapFindValue(K key);
};

// FUNCTION: 0x0051F4F0
template<class K, class V> void* Core::MapFindValue(K key)
{
    int out[2];
    int* node = ((std::map<unsigned int, void*>*)this)->find(out, key);
    void* first = (void*)node[0];
    int second = node[1];
    int endv = this->begin;
    if (first == 0 || first != (void*)this) {
        _invalid_parameter_noinfo();
    }
    if (second != endv) {
        if (first == 0) {
            _invalid_parameter_noinfo();
        }
        if (second == *(int*)((char*)first + 4)) {
            _invalid_parameter_noinfo();
        }
        return (void*)(second + 0x10);
    }
    return (char*)this + 0x10;
}

template void* Core::MapFindValue<unsigned int, void*>(unsigned int);
