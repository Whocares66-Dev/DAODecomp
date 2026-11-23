#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)


__forceinline GFxState::GFxState(int stateType) throw() : unk10(stateType) { SetRefCountMode(1); }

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
GFxFontLib::GFxFontLib() : GFxState(0x12) { fontData = new FontData; }




