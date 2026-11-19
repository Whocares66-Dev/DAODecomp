struct MapTrail {
    int pad[0x13];
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

template <class T> class VectorAtOrEmpty {
public:
    static char s_empty;
};

class MapObject {
public:
    template <class T> void* VectorAtOrEmpty(unsigned int index);
};

// FUNCTION: 0x007C5510
template <> void* MapObject::VectorAtOrEmpty<MapTrail>(unsigned int index)
{
    std::vector<MapTrail>* self = (std::vector<MapTrail>*)this;
    if (index < self->size()) {
        return &(*self)[index];
    }
    return &::VectorAtOrEmpty<MapTrail>::s_empty;
}
