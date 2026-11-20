class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int);
    virtual ~GRefCountBaseImpl() throw() {}
    int pad[3];
};
class GFxSharedState { public: virtual void f(); int pad; };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() {} };
class GLock { public: GLock(unsigned int) throw(); char pad[24]; };
class GFxSharedStateImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxSharedStateImpl> {
public:
    struct Ptr { int* p; Ptr() : p(0) {} operator int*() const { return p; } }; Ptr unk1C;
    int unk20;
    GLock unk24;
    GFxSharedStateImpl(int*) throw();
    virtual ~GFxSharedStateImpl() throw();
    virtual void f();
};
// Constructs the shared state and retains its initial object.
// FUNCTION: 0x009153A0
GFxSharedStateImpl::GFxSharedStateImpl(int* p) throw() : unk20(0), unk24(0) {
    SetRefCountMode(1);
    if (p) ((void (__fastcall *)(int*))(*(int**)p[2]))(p);
    if (unk1C) ((void (__fastcall *)(int*, int))(((int**)unk1C.p[2])[1]))(unk1C, 0);
    unk1C.p = p;
}









