inline void* operator new(unsigned int, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int unk04, unk08, unk0C;
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int mode);
};
class GFxState : public GRefCountBaseImpl {
public:
    int unk10;
    virtual ~GFxState() throw();
    __forceinline GFxState(int stateType) throw() { unk10 = stateType; SetRefCountMode(1); }
};
struct GMemory { static void* __stdcall Alloc(unsigned int size) throw(); };
namespace GFxFontCacheManagerImpl { struct RenEventHandler { RenEventHandler() throw(); }; }
struct FontCacheParams {
    int a, b, c, d, e, f, g;
    FontCacheParams() : a(0x400), b(0x400), c(1), d(0x30), e(2), f(0x100), g(0x200) {}
};
class GFxFontCacheManager : public GFxState {
public:
    FontCacheParams params;
    char unk30;
    float unk34;
    int unk38, unk3C;
    float unk40, unk44;
    int unk48;
    GFxFontCacheManagerImpl::RenEventHandler* unk4C;
    GFxFontCacheManager(char flag);
    virtual ~GFxFontCacheManager();
    void FUN_00972E80(const FontCacheParams* p) throw();
};

// FUNCTION: 0x009746B0
GFxFontCacheManager::GFxFontCacheManager(char flag) : GFxState(0x11)
{
    unk30 = flag;
    unk3C = 0x200;
    unk48 = 1;
    unk34 = 1.0f;
    unk40 = 0.28f;
    unk44 = 0.045f;
    void* m = GMemory::Alloc(0xa10);
    unk4C = m ? new (m) GFxFontCacheManagerImpl::RenEventHandler() : 0;
    FontCacheParams p;
    FUN_00972E80(&p);
}
