#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct Holder { int unk00, unk04, unk08, unk0C; void* ptr; void Release(); };
struct GFxTextParagraphFormat { virtual ~GFxTextParagraphFormat(); virtual void vf1(); int unk04, unk08, unk0C; void* ptr; GFxTextParagraphFormat(); };
// FUNCTION: 0x009205B0
GFxTextParagraphFormat::GFxTextParagraphFormat() {
    ((Holder*)this)->Release();
    ((GRefCountBaseImpl*)this)->GRefCountBaseImpl::~GRefCountBaseImpl();
    __assume(0);
}
