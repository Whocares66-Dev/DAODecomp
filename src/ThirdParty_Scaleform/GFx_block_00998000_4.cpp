// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GFxObject.h"

template<> void GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::clear();
template<> GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>::ghashset_entry(const GTL::ghashset_entry<GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>, GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor>::node_hashf>&);

// From src/ThirdParty_Scaleform/0x00998FE0_GFxTextEditorKit_CalcCursorRectInLineBuffer.cpp
// FUNCTION: 0x00998FE0
bool GFxTextEditorKit::CalcCursorRectInLineBuffer
(UPInt charIndexArg, GRectF* cursorRectArg, UInt* lineIndexArg, UInt* glyphIndexArg, bool avoidComposStrArg)
{
    GASSERT(cursorRectArg);
    pDocView->ForceReformat();
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);

    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line& lineVar = pDocView->LineBuffer[lineIndexVar];

        UPInt osInLineVar = charIndexArg - lineVar.GetTextPos();
        SInt xoffsetVar = 0;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        UInt nGlyphVar = 0;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
            if (geVar.GetLength() != 0 || geVar.IsNewLineChar())
                break;
            xoffsetVar += geVar.GetAdvance();
            ++nGlyphVar;
        }
        for (UInt iVar = 0; iVar < osInLineVar && !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
            xoffsetVar += geVar.GetAdvance();

            if (!avoidComposStrArg || !geVar.IsComposStrGlyph())
                iVar += geVar.GetLength();
            ++nGlyphVar;
        }
        Float wVar = 0;
        if (!gitVar.IsFinished())
        {
            wVar = Float(gitVar.GetGlyph().GetAdvance());
        }
        cursorRectArg->Left = lineVar.GetOffsetX() + Float(xoffsetVar);
        cursorRectArg->Top = lineVar.GetOffsetY();
        cursorRectArg->Right = cursorRectArg->Left + wVar;
        cursorRectArg->Bottom = cursorRectArg->Top + lineVar.GetHeight();
        if (lineIndexArg)
            *lineIndexArg = lineIndexVar;
        if (glyphIndexArg)
            *glyphIndexArg = nGlyphVar;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00999430_GFxTextEditorKit_GetGlyphEntryAtIndex.cpp
// FUNCTION: 0x00999430
const GFxTextLineBuffer::GlyphEntry* GFxTextEditorKit::GetGlyphEntryAtIndex(UPInt charIndexArg, UPInt* textPosArg)
{
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);
    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line* lineVar = pDocView->LineBuffer.GetLine(lineIndexVar);
        if (!lineVar)
            return NULL;
        UInt textPosVar = lineVar->GetTextPos();
        UPInt osInLineVar = charIndexArg - textPosVar;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar->Begin();
        const GFxTextLineBuffer::GlyphEntry* geVar = NULL;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& gePtrVar = gitVar.GetGlyph();
            if (gePtrVar.GetLength() != 0 || gePtrVar.IsNewLineChar())
                break;
        }
        UInt revLenVar = 0;
        for (UInt iVar = 0; iVar <= osInLineVar; ++gitVar)
        {
            textPosVar += revLenVar;
            if (gitVar.IsFinished())
                break;
            geVar = &gitVar.GetGlyph();

            revLenVar = geVar->GetLength();
            iVar += revLenVar;
        }
        if (textPosArg)
            *textPosArg = textPosVar;
        return geVar;
    }
    return NULL;
}

// From src/ThirdParty_Scaleform/0x0099B870_FUN_0099B870.cpp
// FUNCTION: 0x0099B870 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref&, size_t) const;

// From src/ThirdParty_Scaleform/0x0099B8E0_FUN_0099B8E0.cpp
// FUNCTION: 0x0099B8E0 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString::NoCaseKey>(const GASString::NoCaseKey&);

// From src/ThirdParty_Scaleform/0x0099B9D0_FUN_0099B9D0.cpp
// FUNCTION: 0x0099B9D0 std::ghash_set::find_index_core
template ptrdiff_t GASObject::WatchpointHash::container::find_index_core<GASString>(const GASString&, size_t) const;

// From src/ThirdParty_Scaleform/0x0099BA40_FUN_0099BA40.cpp
// FUNCTION: 0x0099BA40 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey&, size_t) const;

// From src/ThirdParty_Scaleform/0x0099BC40_FUN_0099BC40.cpp
// FUNCTION: 0x0099BC40 std::ghash_set::remove_alt
template void GASObject::WatchpointHash::container::remove_alt<GASString>(const GASString&);
