#define GRAPHICS_IFONT_OUT_OF_LINE_DESTRUCTOR
#include "Graphics/IFont.h"

// From src/Rendering/0x0053C420_Graphics_IFont_IFont.cpp
// FUNCTION: 0x0053C420
inline __declspec(noinline) Graphics::IFont::~IFont()
{
}

void dao_emit_IFont_dtor(Graphics::IFont *p)
{
    p->Graphics::IFont::~IFont();
}
