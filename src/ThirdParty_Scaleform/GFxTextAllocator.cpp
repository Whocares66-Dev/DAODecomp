// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"

template<> void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::clear();

// From src/ThirdParty_Scaleform/0x00989BD0_FUN_00989BD0.cpp
// FUNCTION: 0x00989BD0 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::set_raw_capacity(size_t);

// FUNCTION: 0x0098AC40 std::ghash_set<GFxTextFormat>::add<GFxTextFormatPtrWrapper<GFxTextFormat> >
template void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::add<GFxTextFormatPtr>(const GFxTextFormatPtr&, size_t);

// FUNCTION: 0x0098B390 std::ghash_set<GFxTextParagraphFormat>::add<GFxTextParagraphFormat *>
template void GTL::ghash_set<GFxTextParagraphFormatPtr, GFxTextParagraphFormatPtr::HashFunctor>::add<GFxTextParagraphFormat*>(GFxTextParagraphFormat* const&, size_t);

// From src/ThirdParty_Scaleform/0x0098B650_FUN_0098B650.cpp
// FUNCTION: 0x0098B650 std::ghash_set::set
template void GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor>::set<GFxTextFormat*>(GFxTextFormat* const&);

// From src/ThirdParty_Scaleform/0x0098B7D0_FUN_0098B7D0.cpp
// FUNCTION: 0x0098B7D0 GFxTextAllocator::AllocateTextFormat
GFxTextFormat* (GFxTextAllocator::*GFxTextAllocator_AllocateTextFormat)(const GFxTextFormat&) =
    &GFxTextAllocator::AllocateTextFormat;

// From src/ThirdParty_Scaleform/0x0098B850_FUN_0098B850.cpp
// FUNCTION: 0x0098B850 GFxTextAllocator::AllocateParagraphFormat
GFxTextParagraphFormat* (GFxTextAllocator::*GFxTextAllocator_AllocateParagraphFormat)(
    const GFxTextParagraphFormat&) = &GFxTextAllocator::AllocateParagraphFormat;
