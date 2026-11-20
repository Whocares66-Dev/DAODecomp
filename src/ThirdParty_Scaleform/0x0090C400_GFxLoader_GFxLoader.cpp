class GFxSharedState {
public:
    virtual ~GFxSharedState() throw() {}
    void* impl;
    void* stateBag;
};
class GFxLoader : public GFxSharedState {
public:
    virtual ~GFxLoader() throw();
};
// FUNCTION: 0x0090C400
GFxLoader::~GFxLoader() throw() {
    typedef void (__fastcall *Release)(void*, int) throw();
    if (impl) ((Release**)impl)[2][1](impl, 0);
    if (stateBag) ((Release**)stateBag)[2][1](stateBag, 0);
}

