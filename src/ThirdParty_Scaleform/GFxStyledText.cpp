// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

const wchar_t *GFxTextParagraph::TextBuffer::GetCharPtrAt(UPInt osArg) const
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

// FUNCTION: 0x00925160 std::garray<GFxStyledText::HTMLImageTagInfo>::resize_impl

// FUNCTION: 0x00984F40 GFxStyledText::NewLineStr
const char *(GFxStyledText::*EmitNewLineStr)() const = &GFxStyledText::NewLineStr;

// FUNCTION: 0x009851A0 TwipsToPixels<int>
template int TwipsToPixels<int>(int);

// From src/ThirdParty_Scaleform/0x00985FE0_FUN_00985FE0.cpp
// FUNCTION: 0x00985FE0 std::find_index_in_sorted_array<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>

// FUNCTION: 0x00986C60 GFxStyledText::HTMLImageTagInfo::operator=
GFxStyledText::HTMLImageTagInfo &(GFxStyledText::HTMLImageTagInfo::*EmitCopyHTMLImageInfo)(
    const GFxStyledText::HTMLImageTagInfo &) = &GFxStyledText::HTMLImageTagInfo::operator=;

// FUNCTION: 0x00987A30
GFxStyledText::ParagraphsIterator GFxStyledText::GetParagraphByIndex(UPInt indexArg, UPInt *indexInParagraphArg)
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

// FUNCTION: 0x00987A90
GFxStyledText::ParagraphsIterator GFxStyledText::GetNearestParagraphByIndex(UPInt indexArg, UPInt *indexInParagraphArg)
{
    static ParagraphComparator cmp;
    SPInt iVar = GTL::find_nearest_index_in_sorted_array(Paragraphs, indexArg, cmp);
    if (iVar != -1)
    {
        ParagraphsIterator itVar(Paragraphs.Begin() + (int)iVar);
        if (indexInParagraphArg)
        {
            *indexInParagraphArg = indexArg - (*itVar)->GetStartIndex();
        }
        return itVar;
    }
    return ParagraphsIterator();
}

// FUNCTION: 0x00989A00 std::garray_base<GFxStyledText::HTMLImageTagInfo>::push_back
template void GTL::garray_base<GFxStyledText::HTMLImageTagInfo, GFxStyledText::HTMLImageTagInfoArray>::push_back(
    const GFxStyledText::HTMLImageTagInfo &);

// FUNCTION: 0x00989E90 GFxStyledText::GetAllocator

// FUNCTION: 0x0098A080
void GFxStyledText::GetTextAndParagraphFormat(GFxTextFormat *destTextFmtArg, GFxTextParagraphFormat *destParaFmtArg,
                                              UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    GASSERT(destParaFmtArg || destTextFmtArg);

    UPInt indexInParaVar;
    UPInt runLenVar = endPosArg - startPosArg;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    GFxTextFormat finalTextFmtVar;
    GFxTextParagraphFormat finalParaFmtVar;
    int iVar = 0, piVar = 0;
    while (runLenVar > 0 && !araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt lengthInParaVar = GTL::gpmin(runLenVar, paraVar->GetLength());
        if (lengthInParaVar == 0)
            break;
        if (iVar++ == 0)
            finalTextFmtVar = paraVar->GetTextFormat(indexInParaVar, indexInParaVar + lengthInParaVar);
        else
            finalTextFmtVar =
                paraVar->GetTextFormat(indexInParaVar, indexInParaVar + lengthInParaVar).Intersection(finalTextFmtVar);
        if (indexInParaVar == 0)
        {
            const GFxTextParagraphFormat *pfmtVar = paraVar->GetFormat();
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
void DestroyStyledText(GFxStyledText *text)
{
    text->~GFxStyledText();
}
#pragma inline_depth()

// FUNCTION: 0x0098BFC0
void GFxStyledText::SetDefaultTextFormat(const GFxTextFormat &defaultTextFmtArg)
{
    if (defaultTextFmtArg.GetImageDesc())
    {
        GFxTextFormat textfmtVar = defaultTextFmtArg;
        textfmtVar.SetImageDesc(NULL);
        pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(textfmtVar);
    }
    else
        pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(defaultTextFmtArg);
    GASSERT(pDefaultTextFormat);
}

// FUNCTION: 0x0098C0E0
void GFxStyledText::SetDefaultTextFormat(const GFxTextFormat *defaultTextFmtArg)
{
    GASSERT(defaultTextFmtArg);
    if (defaultTextFmtArg->GetImageDesc())
    {
        SetDefaultTextFormat(*defaultTextFmtArg);
    }
    else
    {
        pDefaultTextFormat = const_cast<GFxTextFormat *>(defaultTextFmtArg);
    }
}

// FUNCTION: 0x0098C2F0 std::garray_base<GFxStyledText::ParagraphPtrWrapper>::insert
template void GTL::garray_base<GFxStyledText::ParagraphPtrWrapper, GTL::garray<GFxStyledText::ParagraphPtrWrapper> >::
    insert(size_t, const GFxStyledText::ParagraphPtrWrapper &);

// FUNCTION: 0x0098D360 GFxStyledText::AppendString
#pragma inline_depth(0)
UPInt AppendStyledText(GFxStyledText &text, const char *value, UPInt length, const GFxTextFormat *textFormat,
                       const GFxTextParagraphFormat *paragraphFormat)
{
    return text.AppendString(value, length, textFormat, paragraphFormat);
}
#pragma inline_depth()

// FUNCTION: 0x0098D3A0 GFxStyledText::~GFxStyledText

// FUNCTION: 0x0098D410
GFxStyledText::GFxStyledText(GFxTextAllocator *allocatorArg) : pTextAllocator(allocatorArg), Paragraphs(), RTFlags(0)
{
    GASSERT(allocatorArg);
    pDefaultParagraphFormat = *allocatorArg->AllocateParagraphFormat(GFxTextParagraphFormat());
    pDefaultTextFormat = *allocatorArg->AllocateTextFormat(GFxTextFormat());
}

// Parses UTF-8 HTML into styled text paragraphs via ParseHtmlImpl<char>.
// FUNCTION: 0x009907E0
bool GFxStyledText::ParseHtml(const char *phtml, UPInt htmlSize, HTMLImageTagInfoArray *pimgInfoArr, bool multiline,
                              bool condenseWhite, const GFxTextStyleManager *pstyleMgr)
{
    return ParseHtmlImpl(phtml, htmlSize, pimgInfoArr, multiline, condenseWhite, pstyleMgr);
}

// Parses wide-character HTML into styled text paragraphs via
// ParseHtmlImpl<wchar_t>.
// FUNCTION: 0x009907F0
bool GFxStyledText::ParseHtml(const wchar_t *phtml, UPInt htmlSize, HTMLImageTagInfoArray *pimgInfoArr, bool multiline,
                              bool condenseWhite, const GFxTextStyleManager *pstyleMgr)
{
    return ParseHtmlImpl(phtml, htmlSize, pimgInfoArr, multiline, condenseWhite, pstyleMgr);
}

// FUNCTION: 0x00920600 GFxStyledText::HTMLImageTagInfo::HTMLImageTagInfo
// FUNCTION: 0x00922AE0 GFxStyledText::HTMLImageTagInfo::~HTMLImageTagInfo
// FUNCTION: 0x00922BC0 std::garray_base<GFxStyledText::HTMLImageTagInfo>::reserve

// FUNCTION: 0x00985200 std::find_index_in_sorted_primitive_array<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>
// FUNCTION: 0x00985290 std::find_lower_bound<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>
