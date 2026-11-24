// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)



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
GFxFontLib::GFxFontLib() : GFxState(GFxState::State_FontLib) { fontData = new FontData; }




