struct MeshLightmapRecord {
    int pad[0x12];
    MeshLightmapRecord();
    MeshLightmapRecord(const MeshLightmapRecord& o);
    ~MeshLightmapRecord();
};

namespace std {
template <class T>
struct _Vector_val {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    _Vector_val() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void _Tidy() throw();
    ~_Vector_val() { _Tidy(); }
};

template <class T>
struct vector : public _Vector_val<T> {
    vector(unsigned int n);
    void resize(unsigned int n, T v);
};

// FUNCTION: 0x00577430 std::vector<MeshLightmapRecord>::vector
template <class T>
vector<T>::vector(unsigned int n) {
    if (n > 0)
        this->resize(n, T());
}

template struct vector<MeshLightmapRecord>;
}
