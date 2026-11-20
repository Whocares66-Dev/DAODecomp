namespace GMemory { void* __stdcall Alloc(unsigned int) throw(); }
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    void SetRefCountMode(int) throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFxState : public GRefCountBase<GFxState> {
public:
    __forceinline GFxState() throw() : unk10(0x14) { SetRefCountMode(1); }
    virtual ~GFxState() throw();
    int unk10;
};
__forceinline void* operator new(unsigned int, void* p) throw() { return p; }
class GFxFontMap : public GFxState {
public:
    GFxFontMap();
    virtual ~GFxFontMap() throw();
    int* unk14;
};
// FUNCTION: 0x0090E440
GFxFontMap::GFxFontMap() {
    unk14 = new (GMemory::Alloc(4)) int(0);
}





