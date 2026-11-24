// LTCG probe helper: SetIdentity's address escapes (as when other, non-inlined users or a vtable hold it), so the
// code generator must keep its standard __thiscall convention, as the exe does.
#include "gfx/GRenderer.h"
typedef void (GRenderer::Cxform::*CxformFn)();
CxformFn volatile g_ltcgEscapeSetIdentity = &GRenderer::Cxform::SetIdentity;
