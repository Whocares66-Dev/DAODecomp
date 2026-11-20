namespace std {
template <class T>
struct _Vbase { int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
    _Vbase() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~_Vbase(); };
template <class T>
struct vector : _Vbase<T> {
    void resize(unsigned int n, T v);
    vector(unsigned int n);
};
}

struct Resource {
    Resource();
    Resource(const Resource& other);
    ~Resource();
    int data[16];
};

namespace std {

// FUNCTION: 0x004CE120 std::vector<Resource>::vector
vector<Resource>::vector(unsigned int n) {
    if (n > 0)
        resize(n, Resource());
}

}
