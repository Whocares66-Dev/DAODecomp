class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GFxSharedState { public: virtual ~GFxSharedState() throw() {} int unk14; };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw() {} };
class GLock { public: ~GLock(); };
void __fastcall FUN_009151B0(void*) throw();
class GFxSharedStateImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxSharedStateImpl> {
public:
    void*** unk1C;
    int unk20;
    int unk24;
    virtual ~GFxSharedStateImpl() throw();
};
// Destroys the shared state and releases its associated object.
// FUNCTION: 0x009157D0
GFxSharedStateImpl::~GFxSharedStateImpl() throw() {
    ((GLock*)&unk24)->GLock::~GLock();
    FUN_009151B0(&unk20);
    if (unk1C) ((void (__fastcall *)(void*, int))unk1C[2][1])(unk1C, 0);
}



