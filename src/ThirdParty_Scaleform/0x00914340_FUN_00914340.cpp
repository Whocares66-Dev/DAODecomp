class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GFxSharedState { public: virtual ~GFxSharedState() throw() {} int unk14; };
template<class T> class GFxLogBase { public: virtual ~GFxLogBase() throw() {} };
class GLock { public: ~GLock(); };
void __fastcall FUN_009135f0(void*) throw();
class GFxLoaderImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxLoaderImpl> {
public:
    void*** unk1C;
    void*** unk20;
    int unk24;
    int unk28;
    int unk2C;
    virtual ~GFxLoaderImpl() throw();
};
// Destroys the loader: lock, then releases its two held objects.
// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl() throw() {
    FUN_009135f0(this);
    ((GLock*)&unk2C)->GLock::~GLock();
    if (unk20) ((void (__fastcall *)(void*, int))unk20[2][1])(unk20, 0);
    if (unk1C) ((void (__fastcall *)(void*, int))unk1C[2][1])(unk1C, 0);
}
