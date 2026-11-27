// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

const wchar_t* GFxTextParagraph::TextBuffer::GetCharPtrAt(UPInt osArg) const
{
    if (!pText || osArg >= Size)
    return NULL;
    return &pText[osArg];
}
bool GFxTextParagraph::HasTermNull() const
{
    UPInt lVar = Text.GetSize();
    return (lVar > 0 && *Text.GetCharPtrAt(lVar - 1) == '\0');
}
UPInt GFxTextParagraph::GetLength() const
{
    UPInt lenVar = GetSize();
    if (lenVar > 0 && HasTermNull())
    --lenVar;
    return lenVar;
}

GFxStyledText::ParagraphsIterator GFxStyledText::GetParagraphByIndex(UPInt indexArg, UPInt* indexInParagraphArg)
{
    static ParagraphComparator cmp;
    SPInt iVar = GTL::find_index_in_sorted_array(Paragraphs, indexArg, cmp);
    if (iVar != -1)
    {
        ParagraphsIterator itVar(Paragraphs.Begin() + (int)iVar);
        if (indexInParagraphArg)
        *indexInParagraphArg = indexArg - itVar->GetPtr()->GetStartIndex();
        return itVar;
    }
    return ParagraphsIterator();
}

// FUNCTION: 0x0098A080
void GFxStyledText::GetTextAndParagraphFormat
(GFxTextFormat* destTextFmtArg, GFxTextParagraphFormat* destParaFmtArg, UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    GASSERT(destParaFmtArg || destTextFmtArg);

    UPInt indexInParaVar;
    UPInt runLenVar = endPosArg - startPosArg;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    GFxTextFormat finalTextFmtVar;
    GFxTextParagraphFormat finalParaFmtVar;
    int iVar = 0, piVar = 0;
    while(runLenVar > 0 && !araIterVar.IsFinished())
    {
        GFxTextParagraph* paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt lengthInParaVar = GTL::gpmin(runLenVar, paraVar->GetLength());
        if (lengthInParaVar == 0)
        break;
        if (iVar++ == 0)
        finalTextFmtVar = paraVar->GetTextFormat(indexInParaVar, indexInParaVar + lengthInParaVar);
        else
        finalTextFmtVar = paraVar->GetTextFormat(indexInParaVar, indexInParaVar + lengthInParaVar).Intersection(finalTextFmtVar);
        if (indexInParaVar == 0)
        {
            const GFxTextParagraphFormat* pfmtVar = paraVar->GetFormat();
            if (pfmtVar)
            {
                if (piVar++ == 0)
                finalParaFmtVar = *pfmtVar;
                else
                finalParaFmtVar = pfmtVar->Intersection(finalParaFmtVar);
            }
        }
        GASSERT(runLenVar >= lengthInParaVar);
        runLenVar -= lengthInParaVar;
        ++araIterVar;
    }
    if (destTextFmtArg)
    *destTextFmtArg = finalTextFmtVar;
    if (destParaFmtArg)
    *destParaFmtArg = finalParaFmtVar;
}

#pragma inline_depth(0)
void DestroyStyledText(GFxStyledText* text)
{
    text->~GFxStyledText();
}
#pragma inline_depth()

// FUNCTION: 0x0098D3A0 GFxStyledText::~GFxStyledText

// FUNCTION: 0x0098D410
GFxStyledText::GFxStyledText(GFxTextAllocator* allocatorArg) :
pTextAllocator(allocatorArg),Paragraphs(), RTFlags(0)
{
    GASSERT(allocatorArg);
    pDefaultParagraphFormat = *allocatorArg->AllocateParagraphFormat(GFxTextParagraphFormat());
    pDefaultTextFormat = *allocatorArg->AllocateTextFormat(GFxTextFormat());
}
