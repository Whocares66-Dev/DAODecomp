// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

typedef GTL::garray<GFxImportData::Symbol> ImportSymbols;

// FUNCTION: 0x009116F0 std::garray::resize_impl
template void ImportSymbols::resize_impl(UPInt);

// Taking the address emits the inline member without changing its inlining
// options.
void (GFxImportData::*EmitImportAddSymbol)(const char *, int,
                                           UInt) = &GFxImportData::AddSymbol;

// FUNCTION: 0x00911970 GFxImportData::AddSymbol
