namespace std {
class wstring {
public:
    int pad[7];
    wstring();

};
}
namespace GraphicsStructures {
struct ModelExport {
    ModelExport() {}
    ModelExport(const ModelExport&);
    ~ModelExport();
    std::wstring name;
    int pad[3];
};
}
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// FUNCTION: 0x00567D10
ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, GraphicsStructures::ModelExport());
}

