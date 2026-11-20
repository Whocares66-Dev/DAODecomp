namespace Animation {
namespace AnimationTreeBuilder {

struct MapTrail {
    MapTrail();
    MapTrail(const MapTrail& other);
    ~MapTrail();
    int pad[0x13];
};

}
}

namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}

namespace Animation {
namespace AnimationTreeBuilder {

class MapTrailVector : public std::vector<MapTrail> {
public:
    MapTrailVector(unsigned int n);
};

// FUNCTION: 0x007C8880
MapTrailVector::MapTrailVector(unsigned int n) {
    if (n > 0)
        resize(n, MapTrail());
}

}
}
