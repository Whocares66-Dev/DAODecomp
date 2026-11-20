struct WStringPair {
    int pad[16];
    WStringPair();
};
namespace Graphics {
struct MaterialTextureRequest : WStringPair {
    MaterialTextureRequest(const MaterialTextureRequest&);
    MaterialTextureRequest() {}
    ~MaterialTextureRequest();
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
// FUNCTION: 0x00500BB0
ECBase::ECDynArray<Graphics::MaterialTextureRequest>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, Graphics::MaterialTextureRequest());
}
