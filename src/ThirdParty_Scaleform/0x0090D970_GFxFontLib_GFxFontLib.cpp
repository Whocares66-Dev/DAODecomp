class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    void SetRefCountMode(int) throw();
    virtual ~GRefCountBaseImpl() throw() {}
    int pad4[3];
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> {
public:
    int stateType;
    __forceinline GFxState() : stateType(0x12) { SetRefCountMode(1); }
    virtual ~GFxState() throw() {}
};
namespace GMemory { void* __stdcall Alloc(unsigned int) throw(); }
struct FontData {
    int a, b, c;
    void* operator new(unsigned int size) { return GMemory::Alloc(size); }
    FontData() : a(0), b(0), c(0) {}
};
class GFxFontLib : public GFxState {
public:
    FontData* fontData;
    GFxFontLib();
    virtual ~GFxFontLib() throw() {}
    virtual void vf04();
};
// FUNCTION: 0x0090D970
GFxFontLib::GFxFontLib() { fontData = new FontData; }
