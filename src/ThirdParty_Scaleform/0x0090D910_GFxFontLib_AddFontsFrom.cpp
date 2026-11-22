#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
// GFxState.h publishes a separate reference-count base declaration.
#define GRefCountBaseImpl GFxStateRefCountBaseImpl
#include "GFxState.h"  // verified class header (tools/adopt.py)
#undef GRefCountBaseImpl


struct PointerArray { void FUN_0090D8C0(void**); };
class GFxMovieDefImpl;
struct MovieData { int pad[4]; GFxResource* resource; };
class GFxMovieDefImpl { public: int pad[2]; void*** unk8; int padC[4]; MovieData* unk1C; };
class GFxFontLib : public GFxState { public: PointerArray* fontData; void AddFontsFrom(GFxMovieDefImpl*, bool); };
__forceinline void AddResource(GFxFontLib* owner, GFxMovieDefImpl* volatile& slot, GFxResource* resource) {
    if (resource) ((GRefCountBaseImpl*)resource)->AddRef();
    slot = (GFxMovieDefImpl*)resource;
    owner->fontData->FUN_0090D8C0((void**)&slot);
    if (resource) resource->Release();
}
// FUNCTION: 0x0090D910
void GFxFontLib::AddFontsFrom(GFxMovieDefImpl* volatile movieDef, bool pinFonts) {
    if (fontData) {
        GFxMovieDefImpl* movie = movieDef; if (!movie) return;
        AddResource(this, movieDef, movie->unk1C->resource);
        if (pinFonts && movie->unk8)
            ((void (__thiscall *)(void*, GFxMovieDefImpl*))(*movie->unk8)[2])(movie->unk8, movie);
    }
}






