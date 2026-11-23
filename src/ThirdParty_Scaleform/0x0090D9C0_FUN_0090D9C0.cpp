#define DAO_GFX_STATE_INLINE_DESTRUCTOR
#include "GFxState.h"  // verified class header (tools/adopt.py)

class GFxFontLib : public GFxState {
public:
    void* fontData;
    virtual ~GFxFontLib() throw();
};
namespace GMemory { void __stdcall Free(void* ptr); }
class FontData { public: void Clear(int); };
// Destroys the font data, then chains to GFxState and GRefCountBaseImpl.
// FUNCTION: 0x0090D9C0
GFxFontLib::~GFxFontLib() throw() {
    GFxFontLib* self = this;
    void* data = self->fontData;
    if (data) {
        ((FontData*)data)->Clear(0);
        if (*(void**)data) GMemory::Free(*(void**)data);
        GMemory::Free(data);
    }
}
