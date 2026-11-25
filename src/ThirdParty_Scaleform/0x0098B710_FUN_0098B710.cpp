// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
// GFxTextAllocator::ParagraphFormatStorage's type (a cached set of GFxTextParagraphFormatPtr): replaces a format or inserts it (AllocateParagraphFormat's set).
// FUNCTION: 0x0098B710 std::ghash_set::set
template void GTL::ghash_set<GFxTextParagraphFormatPtr, GFxTextParagraphFormatPtr::HashFunctor>::set<GFxTextParagraphFormat*>(GFxTextParagraphFormat* const&);
