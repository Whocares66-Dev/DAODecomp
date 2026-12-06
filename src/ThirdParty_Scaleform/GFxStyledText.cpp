// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"
#include "gfx/Text/GFxSGMLElementDesc.h"

template <>
void GTL::garray_base<GRangeData<GPtr<GFxTextFormat> >, GTL::garray<GRangeData<GPtr<GFxTextFormat> > > >::insert(
    UPInt index, const GRangeData<GPtr<GFxTextFormat> > &val);

template <>
inline __declspec(noinline) void GTL::garray_base<
    GFxStyledText::ParagraphPtrWrapper,
    GFxStyledText::ParagraphArrayType>::insert(UPInt index, const GFxStyledText::ParagraphPtrWrapper &paragraph)
{
    GASSERT(index <= Size_);
    resize(Size_ + 1);
    if (index < Size_ - 1)
        memmove((void *)(Buffer + index + 1), Buffer + index, sizeof(*Buffer) * (Size_ - 1 - index));
    new (Buffer + index) GFxStyledText::ParagraphPtrWrapper(paragraph);
}

GFxTextParagraph *GFxTextAllocator::AllocateParagraph(const GFxTextParagraph &srcParaArg)
{
    return new GFxTextParagraph(srcParaArg, this);
}

template <>
void GTL::garray_base<GRangeData<GPtr<GFxTextFormat> >, GTL::garray<GRangeData<GPtr<GFxTextFormat> > > >::insert(
    UPInt index, const GRangeData<GPtr<GFxTextFormat> > &val);

// FUNCTION: 0x00984DB0 GFxTextHTMLImageTagDesc::operator==

// FUNCTION: 0x00984E60 GFxTextFormat::SetAlpha

// FUNCTION: 0x00984E80 GFxTextParagraphFormat::IsBullet

// FUNCTION: 0x00984EA0 GFxTextParagraphFormat::SetTabStopsNum

// FUNCTION: 0x00984EC0 GFxTextParagraphFormat::operator==

// FUNCTION: 0x00984F40 GFxStyledText::NewLineStr

// FUNCTION: 0x00984F60
GFxTextParagraph::TextBuffer::TextBuffer(const TextBuffer &oArg, GFxTextAllocator *allocatorArg)
{
    GASSERT(allocatorArg);
    pText = allocatorArg->AllocText(oArg.Size);
    Allocated = Size = oArg.Size;
    memcpy(pText, oArg.pText, sizeof(wchar_t) * oArg.Size);
}

// FUNCTION: 0x00984FA0
void GFxTextParagraph::TextBuffer::Free(GFxTextAllocator *allocatorArg)
{
    allocatorArg->FreeText(pText);
    pText = NULL;
    Size = Allocated = 0;
}

// FUNCTION: 0x00984FC0
const wchar_t *GFxTextParagraph::TextBuffer::GetCharPtrAt(UPInt osArg) const
{
    if (!pText || osArg >= Size)
        return NULL;
    return &pText[osArg];
}

// FUNCTION: 0x00984FE0
wchar_t *GFxTextParagraph::TextBuffer::CreatePosition(GFxTextAllocator *allocatorArg, UPInt osArg, UPInt lengthArg)
{
    GASSERT(osArg <= Size);

    if (Allocated < Size + lengthArg)
    {
        pText = allocatorArg->ReallocText(pText, Allocated, Size + lengthArg);
        GASSERT(pText);
        Allocated = Size + lengthArg;
    }
    if (Size - osArg > 0)
    {
        GASSERT(pText);
        memmove(pText + osArg + lengthArg, pText + osArg, (Size - osArg) * sizeof(wchar_t));
    }
    Size += lengthArg;
    GASSERT(pText != NULL || osArg == 0);
    return pText + osArg;
}

void GFxTextParagraph::TextBuffer::SetString(GFxTextAllocator *allocatorArg, const char *utf8StrArg,
                                             UPInt utf8lengthArg)
{
    UPInt lenVar;
    if (utf8lengthArg == GFC_MAX_UPINT)
        lenVar = GUTF8Util::GetLength(utf8StrArg, gfc_strlen(utf8StrArg));
    else
        lenVar = utf8lengthArg;
    if (Allocated < lenVar)
    {
        pText = allocatorArg->ReallocText(pText, Allocated, lenVar);
        GASSERT(pText);
        Allocated = lenVar;
    }
    if (lenVar > 0)
    {
        GASSERT(pText);
        GUTF8Util::DecodeString(pText, utf8StrArg, lenVar);
    }
    Size = lenVar;
}

// FUNCTION: 0x00985040
void GFxTextParagraph::TextBuffer::Remove(UPInt osArg, UPInt lengthArg)
{
    if (osArg < Size)
    {
        if (osArg + lengthArg >= Size)
            Size = osArg;
        else
        {
            memmove(pText + osArg, pText + osArg + lengthArg, (Size - (osArg + lengthArg)) * sizeof(wchar_t));
            Size -= lengthArg;
        }
    }
}

// FUNCTION: 0x00985090
UPInt GFxTextParagraph::TextBuffer::StrLen(const wchar_t *textArg)
{
    GASSERT(textArg);
    UPInt iVar = 0;
    while (textArg[iVar] != 0)
        ++iVar;
    return iVar;
}

// FUNCTION: 0x009850B0
void GFxTextParagraph::TextBuffer::StripTrailingNull()
{
    if (Size > 0)
    {
        GASSERT(pText);
        if (pText[Size - 1] == '\0')
            --Size;
    }
}

// FUNCTION: 0x009850D0
bool GFxTextParagraph::HasTermNull() const
{
    UPInt lVar = Text.GetSize();
    return (lVar > 0 && *Text.GetCharPtrAt(lVar - 1) == '\0');
}

// FUNCTION: 0x009850F0
bool GFxTextParagraph::HasNewLine() const
{
    UPInt lVar = Text.GetSize();
    if (lVar > 0)
    {
        wchar_t cVar = *Text.GetCharPtrAt(lVar - 1);
        return (cVar == '\r' || cVar == '\n');
    }
    return false;
}

UPInt GFxTextParagraph::TextBuffer::GetLength() const
{
    int lenVar = int(Size);

    if (lenVar > 0 && pText[lenVar - 1] == '\0')
        return Size - 1;

    return Size;
}

// FUNCTION: 0x00985120
UPInt GFxTextParagraph::GetLength() const
{
    UPInt lenVar = GetSize();
    if (lenVar > 0 && HasTermNull())
        --lenVar;
    return lenVar;
}

GFxTextParagraph::GFxTextParagraph(const GFxTextParagraph &oArg, GFxTextAllocator *textAllocatorArg)
    : Text(oArg.Text, textAllocatorArg), pFormat(oArg.pFormat), FormatInfo(oArg.FormatInfo),
      StartIndex(oArg.StartIndex), ModCounter(0)
{
    GASSERT(textAllocatorArg);
    UniqueId = textAllocatorArg->AllocateParagraphId();
}

GFxTextParagraph::FormatRunIterator::FormatRunIterator(const TextFormatArrayType &fmtsArg,
                                                       const TextBuffer &textHandleArg, UPInt indexArg)
    : pFormatInfo(&fmtsArg), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(indexArg)), pText(&textHandleArg),
      CurTextIndex(0)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains((SPInt)indexArg))
        {
            if ((SPInt)indexArg > FormatIterator->Index)
            {
                CurTextIndex = (UPInt)FormatIterator->Index;
                CurTextIndex += FormatIterator->Length;
                ++FormatIterator;
            }
        }
        else
        {
            CurTextIndex = (UPInt)FormatIterator->Index;
        }
    }
}

GFxTextParagraph::FormatRunIterator::FormatRunIterator(const FormatRunIterator &origArg)
    : pFormatInfo(origArg.pFormatInfo), FormatIterator(origArg.FormatIterator), pText(origArg.pText),
      CurTextIndex(origArg.CurTextIndex)
{
}

GFxTextParagraph::CharactersIterator::CharactersIterator(const GFxTextParagraph *paragraphArg)
    : pFormatInfo(&paragraphArg->FormatInfo), FormatIterator(pFormatInfo->Begin()), pText(&paragraphArg->Text),
      CurTextIndex(0)
{
}

// FUNCTION: 0x00985140
const wchar_t *GFxTextParagraph::CharactersIterator::GetRemainingTextPtr(UPInt *lenArg) const
{
    if (!IsFinished())
    {
        if (lenArg)
            *lenArg = pText->GetSize() - CurTextIndex;
        return pText->ToWStr() + CurTextIndex;
    }
    *lenArg = 0;
    return NULL;
}

// FUNCTION: 0x00985180 std::garray_base<GFxStyledText::ParagraphPtrWrapper,std::garray<GFxStyledText::ParagraphPtrWrapper> >::iterator::IsFinished

void GFxTextParagraph::SetTextFormat(GFxTextAllocator *allocatorArg, const GFxTextFormat &fmtArg, UPInt startPosArg,
                                     UPInt endPosArg)
{
    FormatRunIterator itVar = GetIteratorAt(startPosArg);
    if (endPosArg < startPosArg)
        endPosArg = startPosArg;
    SPInt lengthVar = (endPosArg == GFC_MAX_UPINT) ? GFC_MAX_SPINT : endPosArg - startPosArg;
    while (lengthVar > 0 && !itVar.IsFinished())
    {
        const StyledTextRun &runVar = *itVar;
        const UPInt runIndexVar = runVar.Index, runLengthVar = runVar.Length;
        SPInt curIndexVar;
        if (startPosArg > runIndexVar)
            curIndexVar = startPosArg;
        else
            curIndexVar = runIndexVar;
        GFxTextFormat formatVar;
        GPtr<GFxTextFormat> fmtVar;
        if (runVar.pFormat)
        {
            formatVar = runVar.pFormat->Merge(fmtArg);
            fmtVar = *allocatorArg->AllocateTextFormat(formatVar);
        }
        else
        {
            fmtVar = *allocatorArg->AllocateTextFormat(fmtArg);
        }

        UPInt newLenVar = GTL::gpmin(UPInt(runLengthVar - (curIndexVar - runIndexVar)), (UPInt)lengthVar);
        FormatInfo.SetRange(curIndexVar, newLenVar, fmtVar);
        lengthVar -= newLenVar;

        itVar.SetTextPos(runIndexVar + runLengthVar);
    }

    ++ModCounter;
}

GFxTextFormat *GFxTextParagraph::GetTextFormatPtr(UPInt startPosArg) const
{
    FormatRunIterator itVar = GetIteratorAt(startPosArg);
    GFxTextFormat *fmtVar = NULL;
    if (!itVar.IsFinished())
    {
        const StyledTextRun &runVar = *itVar;

        if (runVar.pFormat)
        {
            fmtVar = runVar.pFormat;
        }
    }
    return fmtVar;
}

void GFxTextParagraph::ClearTextFormat(UPInt startPosArg, UPInt endPosArg)
{
    FormatRunIterator itVar = GetIteratorAt(startPosArg);
    if (endPosArg < startPosArg)
        endPosArg = startPosArg;
    SPInt lengthVar = (endPosArg == GFC_MAX_UPINT) ? GFC_MAX_SPINT : endPosArg - startPosArg;
    while (lengthVar > 0 && !itVar.IsFinished())
    {
        const StyledTextRun &runVar = *itVar;
        const UPInt runIndexVar = runVar.Index, runLengthVar = runVar.Length;
        SPInt curIndexVar;
        if (startPosArg > runIndexVar)
            curIndexVar = startPosArg;
        else
            curIndexVar = runIndexVar;

        UPInt newLenVar = GTL::gpmin(UPInt(runLengthVar - (curIndexVar - runIndexVar)), (UPInt)lengthVar);
        FormatInfo.ClearRange(curIndexVar, newLenVar);
        lengthVar -= newLenVar;

        itVar.SetTextPos(runIndexVar + runLengthVar);
    }

    ++ModCounter;
}

void GFxTextParagraph::SetFormat(GFxTextAllocator *allocatorArg, const GFxTextParagraphFormat &fmtArg)
{
    GPtr<GFxTextParagraphFormat> fmtVar;
    if (pFormat)
        fmtVar = *allocatorArg->AllocateParagraphFormat(pFormat->Merge(fmtArg));
    else
        fmtVar = *allocatorArg->AllocateParagraphFormat(fmtArg);
    pFormat = fmtVar;
    ++ModCounter;
}

// FUNCTION: 0x009851A0 TwipsToPixels<int>
template int TwipsToPixels<int>(int);

GFxTextParagraph::FormatRunIterator GFxTextParagraph::GetIterator() const
{
    return FormatRunIterator(FormatInfo, Text);
}

// FUNCTION: 0x009851C0 GFxSGMLCharIter<char>::IsSpace

// FUNCTION: 0x009851E0 GFxSGMLCharIter<char>::IsDigit

// FUNCTION: 0x00985200 std::find_index_in_sorted_primitive_array<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>

// FUNCTION: 0x00985290 std::find_lower_bound<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>

// FUNCTION: 0x009852F0 GFxSGMLParser<char>::ParseInt

// FUNCTION: 0x00985380 GFxSGMLParser<char>::ParseFloat

// FUNCTION: 0x00985490 GFxSGMLParser<wchar_t>::ParseInt

// FUNCTION: 0x00985520 GFxSGMLParser<wchar_t>::ParseFloat

// FUNCTION: 0x00985640 std::ghash_set<GFxTextParagraphFormat>::find_index_core<GFxTextParagraphFormat const *>

#ifdef GFC_BUILD_DEBUG
void GFxTextParagraph::CheckIntegrity() const
{
    const_cast<GFxTextParagraph *>(this)->FormatInfo.CheckIntegrity();

    if (GetLength() != GetSize())
        GASSERT(HasTermNull());
    else
        GASSERT(!HasTermNull());

    for (UPInt i = 0, n = GetLength(); i < n; ++i)
    {
        GASSERT(Text.GetCharPtrAt(i));
        wchar_t c = *Text.GetCharPtrAt(i);
        GASSERT(c != 0);
        if (i + 1 < n)
            GASSERT(c != '\r' && c != '\n');
    }

    for (UPInt i = 0, n = GetSize(), m = 0; i < n; ++i)
    {
        GASSERT(Text.GetCharPtrAt(i));
        wchar_t c = *Text.GetCharPtrAt(i);
        if (c == '\r')
        {
            GASSERT(m == 0);
            m |= 1;
        }
        else if (c == '\n')
        {
            GASSERT(m == 0);
            m |= 2;
        }
        else if (c == 0)
        {
            GASSERT(m == 0);
            m |= 4;
        }

        GASSERT(GetTextFormatPtr(i));
    }

    TextFormatArrayType::Iterator it = const_cast<GFxTextParagraph *>(this)->FormatInfo.Last();
    if (!it.IsFinished())
    {
        TextFormatRunType &r = *it;
        SPInt ni = r.NextIndex();
        UPInt sz = GetSize();
        GASSERT(ni >= 0 && ((UPInt)ni) <= sz);
    }
}
#endif

// FUNCTION: 0x009856A0 GFxSGMLParser<char>::AppendToBuf

// FUNCTION: 0x009856F0 GFxSGMLParser<char>::AppendCharToBuf

// FUNCTION: 0x00985740 GFxSGMLCharIter<char>::StrCompare

// FUNCTION: 0x009857F0 GFxSGMLParser<wchar_t>::AppendToBuf

// FUNCTION: 0x00985840 GFxSGMLParser<wchar_t>::AppendCharToBuf

// FUNCTION: 0x00985880 GFxSGMLCharIter<wchar_t>::StrCompare

// FUNCTION: 0x00985930 GFxFontHandle::operator==

// FUNCTION: 0x00985990 GFxTextHTMLImageTagDesc::GFxTextHTMLImageTagDesc

// FUNCTION: 0x009859F0 GFxTextHTMLImageTagDesc::~GFxTextHTMLImageTagDesc

// FUNCTION: 0x00985A50 GFxTextFormat::SetLetterSpacing

// FUNCTION: 0x00985A80 GFxTextFormat::SetFontSize

const GFxTextParagraph *GFxStyledText::GetLastParagraph() const
{
    ParagraphsConstIterator araIterVar = Paragraphs.Last();
    if (!araIterVar.IsFinished())
    {
        return araIterVar->GetPtr();
    }
    return NULL;
}

// FUNCTION: 0x00985B10 GFxTextFormat::SetImageDesc

// FUNCTION: 0x00985B50 GFxTextFormat::GetImageDesc

// FUNCTION: 0x00985BA0 GFxTextFormat::operator==

// FUNCTION: 0x00985D30 GFxTextParagraph::StyledTextRun::Set

// FUNCTION: 0x00985D80
void GFxTextParagraph::TextBuffer::SetString(GFxTextAllocator *allocatorArg, const wchar_t *strArg, UPInt lengthArg)
{
    if (lengthArg == GFC_MAX_UPINT)
        lengthArg = StrLen(strArg);
    if (Allocated < lengthArg)
    {
        pText = allocatorArg->ReallocText(pText, Allocated, lengthArg);
        GASSERT(pText);
        Allocated = lengthArg;
    }
    if (lengthArg > 0)
    {
        GASSERT(pText);
        memcpy(pText, strArg, lengthArg * sizeof(wchar_t));
    }
    Size = lengthArg;
}

// FUNCTION: 0x00985DD0
void GFxTextParagraph::SetText(GFxTextAllocator *allocatorArg, const wchar_t *stringArg, UPInt lengthArg)
{
    GASSERT(lengthArg <= GFC_MAX_UPINT);
    if (lengthArg != GFC_MAX_UPINT)
    {

        for (SPInt iVar = (SPInt)lengthArg - 1; iVar >= 0; --iVar)
        {
            if (stringArg[iVar] == '\0')
            {
                lengthArg = (UPInt)iVar;
                break;
            }
        }
    }
    Text.SetString(allocatorArg, stringArg, lengthArg);
    ++ModCounter;
}

// FUNCTION: 0x00985E10
void GFxTextParagraph::SetFormat(const GFxTextParagraphFormat *fmtArg)
{
    pFormat = const_cast<GFxTextParagraphFormat *>(fmtArg);
    ++ModCounter;
}

// FUNCTION: 0x00985E50
void GFxStyledText::SetDefaultParagraphFormat(const GFxTextParagraphFormat *defaultParagraphFmtArg)
{
    GASSERT(defaultParagraphFmtArg);
    pDefaultParagraphFormat = const_cast<GFxTextParagraphFormat *>(defaultParagraphFmtArg);
}

// FUNCTION: 0x00985F10 GRangeData<GPtr<GFxTextFormat> >::operator=

// FUNCTION: 0x00985F50 std::garray_base<GRangeData<GPtr<GFxTextFormat> >,std::garray<GRangeData<GPtr<GFxTextFormat> > > >::reserve

// FUNCTION: 0x00986000 std::find_nearest_index_in_sorted_array<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>

// FUNCTION: 0x00986030 GRangeData<GPtr<GFxTextFormat> >::GRangeData<GPtr<GFxTextFormat> >

// FUNCTION: 0x00986060 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::IsFinished

void GFxStyledText::ClearTextFormat(UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    UPInt indexInParaVar, endIndexInParaVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    UPInt runLenVar = endPosArg - startPosArg;
    while (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt araLengthVar = paraVar->GetLength();
        if (indexInParaVar + runLenVar > araLengthVar)
            endIndexInParaVar = indexInParaVar + araLengthVar - indexInParaVar;
        else
            endIndexInParaVar = indexInParaVar + runLenVar;

        if (endIndexInParaVar == araLengthVar && paraVar->HasTermNull())
        {
            ++endIndexInParaVar;
            if (runLenVar != GFC_MAX_UPINT)
                ++runLenVar;
        }

        paraVar->ClearTextFormat(indexInParaVar, endIndexInParaVar);

        GASSERT(runLenVar >= (endIndexInParaVar - indexInParaVar));
        runLenVar -= (endIndexInParaVar - indexInParaVar);
        indexInParaVar = 0;
        ++araIterVar;
    }
}

// FUNCTION: 0x00986080 std::garray_base<GFxSGMLStackElemDesc<wchar_t>,std::garray<GFxSGMLStackElemDesc<wchar_t> > >::reserve

// FUNCTION: 0x00986110 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor> >::find_index<GFxTextParagraphFormat const *>

// FUNCTION: 0x00986170 GRangeDataArray<GPtr<GFxTextFormat> >::FindNearestRangeIndex

// FUNCTION: 0x00986280 GFxSGMLParser<char>::ParseHexInt

// FUNCTION: 0x00986310 GFxSGMLCharIter<char>::DecodeEscapedChar

// FUNCTION: 0x00986580 GFxSGMLCharIter<char>::StrCompare

// FUNCTION: 0x00986610 GFxSGMLParser<wchar_t>::ParseHexInt

// FUNCTION: 0x009866A0 GFxSGMLCharIter<wchar_t>::DecodeEscapedChar

// FUNCTION: 0x00986910 GFxSGMLCharIter<wchar_t>::StrCompare

// FUNCTION: 0x009869A0 std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor>::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor>

// FUNCTION: 0x009869D0 std::find_index_in_sorted_primitive_array<GFxSGMLElementDesc::Comparator<char>,GFxSGMLElementDesc const *,GFxSGMLElementDesc::Comparable<char> >

GFxTextParagraph *GFxStyledText::AppendNewParagraph(const GFxTextParagraphFormat *defParaFmtArg)
{
    UPInt szVar = Paragraphs.size();
    UPInt nextPosVar = 0;
    if (szVar > 0)
    {
        GFxTextParagraph *paraVar = Paragraphs[szVar - 1];
        GASSERT(paraVar);
        nextPosVar = paraVar->GetStartIndex() + paraVar->GetLength();
    }

    Paragraphs.append(GetAllocator()->AllocateParagraph());

    szVar = Paragraphs.size();
    GFxTextParagraph *paraVar = Paragraphs[szVar - 1];
    GASSERT(paraVar);
    paraVar->SetFormat(pTextAllocator, (defParaFmtArg == NULL) ? *pDefaultParagraphFormat : *defParaFmtArg);
    paraVar->SetStartIndex(nextPosVar);
    return paraVar;
}

GFxStyledText *GFxStyledText::CopyStyledText(UPInt startPosArg, UPInt endPosArg) const
{
    GFxStyledText *styledTextVar = new GFxStyledText(GetAllocator());
    CopyStyledText(styledTextVar, startPosArg, endPosArg);
    return styledTextVar;
}

// FUNCTION: 0x00986A70 std::find_index_in_sorted_primitive_array<GFxSGMLElementDesc::Comparator<wchar_t>,GFxSGMLElementDesc const *,GFxSGMLElementDesc::Comparable<wchar_t> >

// From src/ThirdParty_Scaleform/0x00986B30_FUN_00986B30.cpp
// FUNCTION: 0x00986B30
GFxTextParagraph::FormatRunIterator::FormatRunIterator(const TextFormatArrayType &fmtsArg,
                                                       const TextBuffer &textHandleArg)
    : pFormatInfo(&fmtsArg), FormatIterator(fmtsArg.Begin()), pText(&textHandleArg), CurTextIndex(0)
{
}

// FUNCTION: 0x00986B60
GFxTextParagraph *GFxStyledText::GetLastParagraph()
{
    ParagraphsIterator araIterVar = Paragraphs.Last();
    if (!araIterVar.IsFinished())
    {
        return araIterVar->GetPtr();
    }
    return NULL;
}

// FUNCTION: 0x00986B80 std::garray<GRangeData<GPtr<GFxTextFormat>>>::resize_impl

void GFxStyledText::RemoveParagraph(ParagraphsIterator &araIterArg, GFxTextParagraph *paraArg)
{
    OnParagraphRemoving(*paraArg);
    paraArg->FreeText(pTextAllocator);
    araIterArg.remove();
}

// FUNCTION: 0x00985FE0 std::find_index_in_sorted_array<GFxStyledText::ParagraphComparator,std::garray<GFxStyledText::ParagraphPtrWrapper>,unsigned int>
// FUNCTION: 0x00986C60 GFxStyledText::HTMLImageTagInfo::operator=
GFxStyledText::HTMLImageTagInfo &(GFxStyledText::HTMLImageTagInfo::*EmitCopyHTMLImageInfo())(
    const GFxStyledText::HTMLImageTagInfo &)
{
    return &GFxStyledText::HTMLImageTagInfo::operator=;
}

void GFxStyledText::OnTextRemoving(UPInt startPosArg, UPInt lengthArg)
{
    GUNUSED2(startPosArg, lengthArg);
}

void GFxStyledText::OnParagraphRemoving(const GFxTextParagraph &araArg)
{
    GUNUSED(araArg);
}

#ifdef GFC_BUILD_DEBUG
void GFxStyledText::CheckIntegrity() const
{
    ParagraphsIterator paraIter = GetParagraphIterator();
    UPInt pos = 0;
    for (; !paraIter.IsFinished(); ++paraIter)
    {
        GFxTextParagraph *ppara = *paraIter;
        GASSERT(ppara);
        GASSERT(ppara->GetSize() != 0);
        GASSERT(ppara->GetLength() != 0 || GetLastParagraph() == ppara);
        ppara->CheckIntegrity();
        GASSERT(pos == ppara->GetStartIndex());
        pos += ppara->GetLength();

        GASSERT(GetLastParagraph() != ppara || ppara->HasTermNull());
    }
}
#endif

GFxStyledText::CharactersIterator::CharactersIterator(GFxStyledText *textArg)
    : Paragraphs(textArg->GetParagraphIterator()), pText(textArg), FirstCharInParagraphIndex(0)
{
    if (!Paragraphs.IsFinished())
    {
        GFxTextParagraph *paraVar = *Paragraphs;
        GASSERT(paraVar);
        FirstCharInParagraphIndex = paraVar->GetStartIndex();
        Characters = paraVar->GetCharactersIterator();
    }
}

GFxStyledText::CharactersIterator::CharactersIterator(GFxStyledText *textArg, SInt indexArg) : pText(textArg)
{
    UPInt indexInParaVar;
    Paragraphs = textArg->GetParagraphByIndex(indexArg, &indexInParaVar);
    if (!Paragraphs.IsFinished())
    {
        GFxTextParagraph *paraVar = *Paragraphs;
        GASSERT(paraVar);
        FirstCharInParagraphIndex = paraVar->GetStartIndex();
        Characters = paraVar->GetCharactersIterator(indexInParaVar);
    }
}

GFxStyledText::CharacterInfo &GFxStyledText::CharactersIterator::operator*()
{
    GFxTextParagraph::CharacterInfo &chInfoVar = *Characters;
    CharInfoPlaceHolder.Character = chInfoVar.Character;
    CharInfoPlaceHolder.Index = chInfoVar.Index + FirstCharInParagraphIndex;
    CharInfoPlaceHolder.pOriginalFormat = chInfoVar.pFormat;
    CharInfoPlaceHolder.pParagraph = *Paragraphs;
    return CharInfoPlaceHolder;
}

void GFxStyledText::CharactersIterator::operator++()
{
    ++Characters;
    if (Characters.IsFinished())
    {
        ++Paragraphs;
        if (!Paragraphs.IsFinished())
        {
            GFxTextParagraph *paraVar = *Paragraphs;
            GASSERT(paraVar);
            FirstCharInParagraphIndex = paraVar->GetStartIndex();
            Characters = paraVar->GetCharactersIterator();
        }
    }
}

// FUNCTION: 0x00986CD0 GFxSGMLCharIter<wchar_t>::operator++

// FUNCTION: 0x00986D00 GFxSGMLCharIter<char>::operator++

// FUNCTION: 0x00986D30 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor> >::find_index<GFxTextFormat const *>

// FUNCTION: 0x00986D90 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor> >::find_index_core<GFxTextFormat const *>

// FUNCTION: 0x00986DF0 GRangeDataArray<GPtr<GFxTextFormat> >::GetIteratorByNearestIndex

// FUNCTION: 0x00986E30 GFxSGMLElementDesc::FindElem<char>
// FUNCTION: 0x00986E80 GFxSGMLElementDesc::FindElem<wchar_t>

template <class Char>
bool GFxStyledText::ParseHtmlImpl(const Char *phtml, UPInt htmlSize, GFxStyledText::HTMLImageTagInfoArray *pimgInfoArr,
                                  bool multiline, bool condenseWhite, const GFxTextStyleManager *pstyleMgr)
{
    static const GFxSGMLElementDesc elementsTable[] = {
        {"A", GFxHTML_A, true, false},     {"B", GFxHTML_B, true, false},
        {"BR", GFxHTML_BR, false, true},   {"FONT", GFxHTML_FONT, true, false},
        {"I", GFxHTML_I, true, false},     {"IMG", GFxHTML_IMG, false, true},
        {"LI", GFxHTML_LI, false, false},  {"P", GFxHTML_P, false, false},
        {"SBR", GFxHTML_BR, false, true},  {"SPAN", GFxHTML_SPAN, true, false},
        {"TAB", GFxHTML_TAB, false, true}, {"TEXTFORMAT", GFxHTML_TEXTFORMAT, true, false},
        {"U", GFxHTML_U, true, false}};

    static const GFxSGMLElementDesc attributesTable[] = {{"ALIGN", GFxHTML_ALIGN},
                                                         {"ALPHA", GFxHTML_ALPHA},
                                                         {"BASELINE", GFxHTML_BASELINE},
                                                         {"BLOCKINDENT", GFxHTML_BLOCKINDENT},
                                                         {"CENTER", GFxHTML_CENTER},
                                                         {"CLASS", GFxHTML_CLASS},
                                                         {"COLOR", GFxHTML_COLOR},
                                                         {"FACE", GFxHTML_FACE},
                                                         {"HEIGHT", GFxHTML_HEIGHT},
                                                         {"HREF", GFxHTML_HREF},
                                                         {"HSPACE", GFxHTML_HSPACE},
                                                         {"ID", GFxHTML_ID},
                                                         {"INDENT", GFxHTML_INDENT},
                                                         {"JUSTIFY", GFxHTML_JUSTIFY},
                                                         {"KERNING", GFxHTML_KERNING},
                                                         {"LEADING", GFxHTML_LEADING},
                                                         {"LEFT", GFxHTML_LEFT},
                                                         {"LEFTMARGIN", GFxHTML_LEFTMARGIN},
                                                         {"LETTERSPACING", GFxHTML_LETTERSPACING},
                                                         {"RIGHT", GFxHTML_RIGHT},
                                                         {"RIGHTMARGIN", GFxHTML_RIGHTMARGIN},
                                                         {"SIZE", GFxHTML_SIZE},
                                                         {"SRC", GFxHTML_SRC},
                                                         {"TABSTOPS", GFxHTML_TABSTOPS},
                                                         {"TARGET", GFxHTML_TARGET},
                                                         {"VSPACE", GFxHTML_VSPACE},
                                                         {"WIDTH", GFxHTML_WIDTH}};

    GTL::garray<GFxSGMLStackElemDesc<Char> > elementsStack;

    GFxSGMLParser<Char> parser(phtml, htmlSize);
    if (condenseWhite)
        parser.SetCondenseWhite();

    int type;
    GFxTextParagraph *pcurPara = NULL;
    const GFxSGMLElementDesc *plastElemDesc = NULL;
    int p_elem_is_opened = 0;

    GFxTextFormat defaultTextFmt = *GetDefaultTextFormat();
    GFxTextParagraphFormat defaultParaFmt = *GetDefaultParagraphFormat();
    if (!defaultTextFmt.IsUrlSet())
    {

        defaultTextFmt.SetUrl("");
        SetDefaultTextFormat(defaultTextFmt);
    }
    GFxTextFormat lastFormat = defaultTextFmt;

    while ((type = parser.GetNext()) != SGMLPS_FINISHED && type != SGMLPS_ERROR)
    {
        switch (type)
        {
        case SGMLPS_START_ELEMENT: {
            const Char *elemName;
            UPInt elemLen;

            parser.ParseStartElement(&elemName, &elemLen);

            const GFxSGMLElementDesc *pelemDesc = GFxSGMLElementDesc::FindElem<Char>(
                elemName, elemLen, elementsTable, sizeof(elementsTable) / sizeof(elementsTable[0]));
            plastElemDesc = pelemDesc;

            int prevStackIndex = int(elementsStack.size() - 1);

            if (pelemDesc && pelemDesc->EmptyElement)
            {
                switch (pelemDesc->ElemId)
                {
                case GFxHTML_BR:

                    if (multiline)
                        AppendString(NewLineStr(), 1);
                    break;
                case GFxHTML_TAB:
                    AppendString("\t", 1);
                    break;
                case GFxHTML_IMG: {
                    if (pimgInfoArr)
                    {
                        const Char *pattrName;
                        UPInt attrSz;
                        pimgInfoArr->push_back(HTMLImageTagInfo());
                        HTMLImageTagInfo &imgInfo = (*pimgInfoArr)[pimgInfoArr->size() - 1];
                        pcurPara = GetLastParagraph();
                        if (pcurPara == NULL)
                            pcurPara = AppendNewParagraph(&defaultParaFmt);
                        GFxTextFormat imgCharFmt;
                        imgInfo.ParaId = pcurPara->GetId();
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                UPInt attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_SRC:
                                        imgInfo.Url.AppendString(pattrVal, attrValSz);
                                        break;
                                    case GFxHTML_ID:
                                        imgInfo.Id.AppendString(pattrVal, attrValSz);
                                        break;
                                    case GFxHTML_ALIGN:
                                        pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                            pattrVal, attrValSz, attributesTable,
                                            sizeof(attributesTable) / sizeof(attributesTable[0]));
                                        if (pattrDesc)
                                        {
                                            switch (pattrDesc->ElemId)
                                            {
                                            case GFxHTML_LEFT:
                                                imgInfo.Alignment = HTMLImageTagInfo::Align_Left;
                                                break;
                                            case GFxHTML_RIGHT:
                                                imgInfo.Alignment = HTMLImageTagInfo::Align_Right;
                                                break;
                                            case GFxHTML_BASELINE:
                                                imgInfo.Alignment = HTMLImageTagInfo::Align_BaseLine;
                                                break;
                                            default:
                                                break;
                                            }
                                        }
                                        break;
                                    case GFxHTML_WIDTH: {
                                        int v;
                                        if (parser.ParseInt(&v, pattrVal, attrValSz) && v >= 0)
                                        {
                                            imgInfo.Width = PixelsToTwips((UInt)v);
                                        }
                                    }
                                    break;
                                    case GFxHTML_HEIGHT: {
                                        int v;
                                        if (parser.ParseInt(&v, pattrVal, attrValSz) && v >= 0)
                                        {
                                            imgInfo.Height = PixelsToTwips((UInt)v);
                                        }
                                    }
                                    break;
                                    case GFxHTML_VSPACE: {
                                        int v;
                                        if (parser.ParseInt(&v, pattrVal, attrValSz))
                                        {
                                            imgInfo.VSpace = PixelsToTwips(v);
                                        }
                                    }
                                    break;
                                    case GFxHTML_HSPACE: {
                                        int v;
                                        if (parser.ParseInt(&v, pattrVal, attrValSz))
                                        {
                                            imgInfo.HSpace = PixelsToTwips(v);
                                        }
                                    }
                                    break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
                        GPtr<GFxTextHTMLImageTagDesc> ptextImageDesc = *new GFxTextHTMLImageTagDesc;
                        imgCharFmt.SetImageDesc(ptextImageDesc);
                        ptextImageDesc->ScreenWidth = imgInfo.Width;
                        ptextImageDesc->ScreenHeight = imgInfo.Height;
                        ptextImageDesc->VSpace = imgInfo.VSpace;
                        ptextImageDesc->HSpace = imgInfo.HSpace;
                        ptextImageDesc->Url = imgInfo.Url;
                        ptextImageDesc->Id = imgInfo.Id;
                        ptextImageDesc->Alignment = imgInfo.Alignment;
                        imgInfo.pTextImageDesc = ptextImageDesc;
                        GFxTextFormat *ptextFmt;
                        const GFxTextParagraphFormat *pparaFmt;
                        if (prevStackIndex >= 0)
                        {
                            ptextFmt = &elementsStack[prevStackIndex].TextFmt;
                            pparaFmt = &elementsStack[prevStackIndex].ParaFmt;
                        }
                        else
                        {
                            ptextFmt = &defaultTextFmt;
                            pparaFmt = &defaultParaFmt;
                        }
                        if (ptextFmt->IsUrlSet())
                            imgCharFmt.SetUrl(ptextFmt->GetUrl());
                        AppendString(" ", 1, &imgCharFmt, pparaFmt);
                        ptextFmt->SetImageDesc(NULL);
                        SetDefaultTextFormat(*ptextFmt);
                    }
                }
                break;
                default:
                    break;
                }
            }
            else
            {
                UPInt curPos = GetLength();
                elementsStack.push_back(GFxSGMLStackElemDesc<Char>(elemName, elemLen, pelemDesc, 0));
                GFxSGMLStackElemDesc<Char> &stackElem = elementsStack[elementsStack.size() - 1];
                stackElem.StartPos = curPos;
                if (prevStackIndex >= 0)
                {
                    stackElem.TextFmt = elementsStack[prevStackIndex].TextFmt;
                    stackElem.ParaFmt = elementsStack[prevStackIndex].ParaFmt;
                }
                else
                {
                    stackElem.TextFmt = defaultTextFmt;
                    stackElem.ParaFmt = defaultParaFmt;
                }

                if (!pelemDesc)
                {
#ifndef GFC_NO_CSS_SUPPORT

                    if (pstyleMgr)
                    {
                        const GFxTextStyle *pstyle = pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Tag, elemName, elemLen);
                        if (pstyle)
                        {
                            stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->ParagraphFormat);
                            stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                        }
                    }
#endif
                }
                else
                {
                    switch (pelemDesc->ElemId)
                    {
                    case GFxHTML_A:
                        const Char *pattrName;
                        UPInt attrSz;
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                size_t attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_HREF:
                                        stackElem.TextFmt.SetUrl(pattrVal, attrValSz);
                                        break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
#ifndef GFC_NO_CSS_SUPPORT
                        if (pstyleMgr)
                        {

                            const GFxTextStyle *pstyle = pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Tag, "a");
                            if (pstyle)
                            {

                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                            }
                            if (stackElem.TextFmt.IsUrlSet())
                            {

                                const GFxTextStyle *pstyle = pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Tag, "a:link");
                                if (pstyle)
                                {

                                    stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                                }
                            }
                        }
#endif
                        break;
                    case GFxHTML_LI: {
                        stackElem.ParaFmt.SetBullet();
                        pcurPara = GetLastParagraph();
                        if (pcurPara == NULL)
                            pcurPara = AppendNewParagraph(&stackElem.ParaFmt);
                        else if (pcurPara->GetLength() == 0)
                            pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                        else
                        {
                            if (multiline)
                                AppendString(NewLineStr(), 1);
                            pcurPara = GetLastParagraph();
                            pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                        }
#ifndef GFC_NO_CSS_SUPPORT

                        if (pstyleMgr)
                        {
                            const GFxTextStyle *pstyle =
                                pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Tag, elemName, elemLen);
                            if (pstyle)
                            {
                                stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->ParagraphFormat);
                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                                pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);
                            }
                        }
#endif
                        break;
                    }
                    case GFxHTML_P: {
                        if ((pcurPara = GetLastParagraph()) == NULL)
                        {

                            pcurPara = AppendNewParagraph();
                        }
                        else if (p_elem_is_opened)
                        {
                            if (multiline)
                                AppendString(NewLineStr(), 1);
                            pcurPara = GetLastParagraph();
                        }
#ifndef GFC_NO_CSS_SUPPORT

                        if (pstyleMgr)
                        {
                            const GFxTextStyle *pstyle =
                                pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Tag, elemName, elemLen);
                            if (pstyle)
                            {
                                stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->ParagraphFormat);
                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                            }
                        }
#endif

                        const Char *pattrName;
                        UPInt attrSz;
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                UPInt attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_CLASS: {
#ifndef GFC_NO_CSS_SUPPORT

                                        if (pstyleMgr)
                                        {
                                            const GFxTextStyle *pstyle =
                                                pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Class, pattrVal, attrValSz);
                                            if (pstyle)
                                            {
                                                stackElem.ParaFmt = stackElem.ParaFmt.Merge(pstyle->ParagraphFormat);
                                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                                            }
                                        }
#endif
                                    }
                                    break;
                                    case GFxHTML_ALIGN: {
                                        pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                            pattrVal, attrValSz, attributesTable,
                                            sizeof(attributesTable) / sizeof(attributesTable[0]));
                                        if (pattrDesc)
                                        {
                                            switch (pattrDesc->ElemId)
                                            {
                                            case GFxHTML_LEFT:
                                                stackElem.ParaFmt.SetAlignment(GFxTextParagraphFormat::Align_Left);
                                                break;
                                            case GFxHTML_RIGHT:
                                                stackElem.ParaFmt.SetAlignment(GFxTextParagraphFormat::Align_Right);
                                                break;
                                            case GFxHTML_CENTER:
                                                stackElem.ParaFmt.SetAlignment(GFxTextParagraphFormat::Align_Center);
                                                break;
                                            case GFxHTML_JUSTIFY:
                                                stackElem.ParaFmt.SetAlignment(GFxTextParagraphFormat::Align_Justify);
                                                break;
                                            default:
                                                break;
                                            }
                                        }
                                    }
                                    break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
                        if (pcurPara->GetLength() == 0)
                            pcurPara->SetFormat(GetAllocator(), stackElem.ParaFmt);

                        ++p_elem_is_opened;
                        break;
                    }
                    case GFxHTML_B:
                        stackElem.TextFmt.SetBold(true);
                        break;
                    case GFxHTML_I:
                        stackElem.TextFmt.SetItalic(true);
                        break;
                    case GFxHTML_U:
                        stackElem.TextFmt.SetUnderline(true);
                        break;
                    case GFxHTML_FONT: {
                        const Char *pattrName;
                        UPInt attrSz;
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                UPInt attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_COLOR:

                                        if (*pattrVal == '#')
                                        {
                                            UInt32 color;
                                            if (parser.ParseHexInt(&color, pattrVal + 1, attrValSz - 1))
                                            {
                                                stackElem.TextFmt.SetColor32(color);
                                            }
                                        }
                                        break;
                                    case GFxHTML_FACE:
                                        stackElem.TextFmt.SetFontList(pattrVal, attrValSz);
                                        break;
                                    case GFxHTML_SIZE:

                                        int sz;
                                        if (parser.ParseInt(&sz, pattrVal, attrValSz) && sz >= 0)
                                        {
                                            stackElem.TextFmt.SetFontSize((Float)sz);
                                        }
                                        break;
                                    case GFxHTML_KERNING:

                                        int kern;
                                        if (parser.ParseInt(&kern, pattrVal, attrValSz) && kern >= 0)
                                        {
                                            if (kern)
                                                stackElem.TextFmt.SetKerning();
                                            else
                                                stackElem.TextFmt.ClearKerning();
                                        }
                                        break;
                                    case GFxHTML_LETTERSPACING:

                                        Float ls;
                                        if (parser.ParseFloat(&ls, pattrVal, attrValSz))
                                        {
                                            stackElem.TextFmt.SetLetterSpacing(ls);
                                        }
                                        break;

                                    case GFxHTML_ALPHA:

                                        if (*pattrVal == '#')
                                        {
                                            UInt32 alpha;
                                            if (parser.ParseHexInt(&alpha, pattrVal + 1, attrValSz - 1))
                                            {
                                                stackElem.TextFmt.SetAlpha(UInt8(alpha));
                                            }
                                        }
                                        break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
                    }

                    break;
                    case GFxHTML_TEXTFORMAT: {
                        const Char *pattrName;
                        UPInt attrSz;
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                UPInt attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_INDENT: {

                                        int indent;
                                        if (parser.ParseInt(&indent, pattrVal, attrValSz))
                                        {
                                            stackElem.ParaFmt.SetIndent(indent);
                                        }
                                        break;
                                    }
                                    case GFxHTML_BLOCKINDENT: {

                                        int indent;
                                        if (parser.ParseInt(&indent, pattrVal, attrValSz) && indent >= 0)
                                        {
                                            stackElem.ParaFmt.SetBlockIndent((UInt)indent);
                                        }
                                        break;
                                    }
                                    case GFxHTML_LEADING: {

                                        int leading;
                                        if (parser.ParseInt(&leading, pattrVal, attrValSz))
                                        {
                                            stackElem.ParaFmt.SetLeading(leading);
                                        }
                                        break;
                                    }
                                    case GFxHTML_LEFTMARGIN: {

                                        int margin;
                                        if (parser.ParseInt(&margin, pattrVal, attrValSz) && margin >= 0)
                                        {
                                            stackElem.ParaFmt.SetLeftMargin((UInt)margin);
                                        }
                                        break;
                                    }
                                    case GFxHTML_RIGHTMARGIN: {

                                        int margin;
                                        if (parser.ParseInt(&margin, pattrVal, attrValSz) && margin >= 0)
                                        {
                                            stackElem.ParaFmt.SetRightMargin((UInt)margin);
                                        }
                                        break;
                                    }
                                    case GFxHTML_TABSTOPS: {

                                        UPInt i = 0;
                                        while (i < attrValSz && GFxSGMLCharIter<Char>::IsSpace(pattrVal[i]))
                                            ++i;
                                        if (pattrVal[i] == '[')
                                            ++i;
                                        UInt n = 1;
                                        UPInt j;
                                        for (j = i; j < attrValSz && pattrVal[j] != ']'; ++j)
                                        {
                                            if (pattrVal[j] == ',')
                                                ++n;
                                        }
                                        stackElem.ParaFmt.SetTabStopsNum(n);
                                        UInt idx = 0;
                                        for (j = i; j < attrValSz && pattrVal[j] != ']';)
                                        {
                                            UInt v = 0;
                                            for (; j < attrValSz && GFxSGMLCharIter<Char>::IsDigit(pattrVal[j]); ++j)
                                            {
                                                v *= 10;
                                                v += (pattrVal[j] - '0');
                                            }
                                            while (j < attrValSz && GFxSGMLCharIter<Char>::IsSpace(pattrVal[j]))
                                                ++j;
                                            stackElem.ParaFmt.SetTabStopsElement(idx, v);
                                            ++idx;
                                            if (pattrVal[j] == ',')
                                            {
                                                ++j;
                                                while (j < attrValSz && GFxSGMLCharIter<Char>::IsSpace(pattrVal[j]))
                                                    ++j;
                                            }
                                        }
                                    }
                                    break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    break;
                    case GFxHTML_SPAN: {
#ifndef GFC_NO_CSS_SUPPORT
                        const Char *pattrName;
                        UPInt attrSz;
                        while (parser.GetNextAttribute(&pattrName, &attrSz))
                        {
                            const GFxSGMLElementDesc *pattrDesc = GFxSGMLElementDesc::FindElem<Char>(
                                pattrName, attrSz, attributesTable,
                                sizeof(attributesTable) / sizeof(attributesTable[0]));
                            if (pattrDesc)
                            {
                                const Char *pattrVal;
                                UPInt attrValSz;
                                if (parser.GetNextAttributeValue(&pattrVal, &attrValSz))
                                {
                                    switch (pattrDesc->ElemId)
                                    {
                                    case GFxHTML_CLASS:

                                        if (pstyleMgr)
                                        {
                                            const GFxTextStyle *pstyle =
                                                pstyleMgr->GetStyle(GFxTextStyleKey::CSS_Class, pattrVal, attrValSz);
                                            if (pstyle)
                                            {

                                                stackElem.TextFmt = stackElem.TextFmt.Merge(pstyle->TextFormat);
                                            }
                                        }
                                        break;
                                    default:
                                        break;
                                    }
                                }
                            }
                        }
#endif
                    }
                    break;
                    default:
                        break;
                    }
                }
            }
        }
        break;
        case SGMLPS_CONTENT: {
            const Char *content;
            UPInt contentSize;
            if (parser.ParseContent(&content, &contentSize))
            {
                if (contentSize > 0)
                {
                    pcurPara = GetLastParagraph();

                    if (!condenseWhite || contentSize > 1 || content[0] != ' ' || pcurPara->GetLength() > 0)
                    {
                        if (elementsStack.size() > 0)
                        {
                            GFxSGMLStackElemDesc<Char> &stackElem = elementsStack[elementsStack.size() - 1];
                            AppendString(content, contentSize, &stackElem.TextFmt, &stackElem.ParaFmt);
                            lastFormat = stackElem.TextFmt;
                        }
                        else
                        {
                            AppendString(content, contentSize);
                        }
                    }
                }
            }
        }
        break;
        case SGMLPS_END_ELEMENT:
        case SGMLPS_EMPTY_ELEMENT_FINISHED: {
            const Char *elemName = NULL;
            UPInt elemLen = 0;

            UPInt startPos;
            const GFxSGMLStackElemDesc<Char> *pstackElem = NULL;
            if (type == SGMLPS_END_ELEMENT)
            {
                if (elementsStack.size() > 0)
                    pstackElem = &elementsStack[elementsStack.size() - 1];
                parser.ParseEndElement(&elemName, &elemLen);
            }
            else
            {

                if (plastElemDesc)
                {
                    if (plastElemDesc->EmptyElement)
                        break;
                }
                if (elementsStack.size() > 0)
                {
                    pstackElem = &elementsStack[elementsStack.size() - 1];
                    elemName = pstackElem->pElemName;
                    elemLen = pstackElem->ElemNameSize;
                }
                else
                    break;
            }
            if (pstackElem)
            {

                if (parser.StrCompare(elemName, elemLen, pstackElem->pElemName, pstackElem->ElemNameSize) != 0)
                {

                    const GFxSGMLElementDesc *pelemDesc = GFxSGMLElementDesc::FindElem<Char>(
                        elemName, elemLen, elementsTable, sizeof(elementsTable) / sizeof(elementsTable[0]));
                    if (pelemDesc && p_elem_is_opened &&
                        (pelemDesc->ElemId == GFxHTML_P || pelemDesc->ElemId == GFxHTML_LI))
                    {

                        while (elementsStack.size() > 0)
                        {
                            const GFxSGMLStackElemDesc<Char> &stackElem = elementsStack[elementsStack.size() - 1];
                            if (stackElem.pElemDesc && pelemDesc->ElemId == stackElem.pElemDesc->ElemId)
                                break;
                            elementsStack.pop_back();
                        }
                        if (elementsStack.size() > 0)
                            pstackElem = &elementsStack[elementsStack.size() - 1];
                        else
                            break;
                    }
                    else
                        break;
                }
                bool isDisplaySet = pstackElem->ParaFmt.IsDisplaySet();
                GFxTextParagraphFormat::DisplayType display = pstackElem->ParaFmt.GetDisplay();
                plastElemDesc = pstackElem->pElemDesc;
                startPos = pstackElem->StartPos;
                elementsStack.pop_back();

                if (plastElemDesc)
                {
                    switch (plastElemDesc->ElemId)
                    {
                    case GFxHTML_P:
                        --p_elem_is_opened;

                        if (type == SGMLPS_EMPTY_ELEMENT_FINISHED)
                            break;
                    case GFxHTML_LI:
                        if (multiline)
                            AppendString(NewLineStr(), 1);
                        break;
                    default:
                        break;
                    }
                }
                else
                {

                    if (pstyleMgr)
                    {

                        if (isDisplaySet)
                        {
                            switch (display)
                            {
                            case GFxTextParagraphFormat::Display_Block:

                                if (multiline)
                                    AppendString(NewLineStr(), 1);
                                break;
                            case GFxTextParagraphFormat::Display_None: {

                                UPInt curPos = GetLength();
                                if (multiline)
                                {
                                    AppendString(NewLineStr(), 1);
                                }
                                Remove(startPos, curPos - startPos);
                                break;
                            }
                            default:;
                            }
                        }
                    }
                }
            }
            else
            {

                break;
            }
        }
        break;
        default:
            break;
        }
    }
    if (elementsStack.size() > 0)
    {
        GFxSGMLStackElemDesc<Char> &stackElem = elementsStack[elementsStack.size() - 1];
        SetDefaultTextFormat(stackElem.TextFmt);
        SetDefaultParagraphFormat(stackElem.ParaFmt);
    }
    else
    {
        SetDefaultTextFormat(defaultTextFmt);
        SetDefaultParagraphFormat(defaultParaFmt);
    }
    EnsureTermNull();

    GFxTextParagraph *ppara = GetLastParagraph();
    if (ppara && ppara->GetLength() == 0)
    {
        ParagraphsIterator paraIter = Paragraphs.Last();
        while (!paraIter.IsFinished())
        {
            GFxTextParagraph *pcurPara = paraIter->GetPtr();
            if (pcurPara->GetLength() <= 1)
            {
                pcurPara->SetTextFormat(GetAllocator(), lastFormat, 0, GFC_MAX_UPINT);
            }
            else
                break;
            --paraIter;
        }
    }

    CheckIntegrity();
    return true;
}

// FUNCTION: 0x00986ED0 GFxSGMLParser<char>::SkipName

// FUNCTION: 0x00986F40 GFxSGMLParser<char>::SkipSpaces

// FUNCTION: 0x00986FA0 GFxSGMLParser<char>::SkipComment

// FUNCTION: 0x00987050 GFxSGMLParser<char>::SkipAttribute

// FUNCTION: 0x00987180 GFxSGMLParser<char>::ParseName

// FUNCTION: 0x00987290 GFxSGMLParser<wchar_t>::SkipName

// FUNCTION: 0x00987300 GFxSGMLParser<wchar_t>::SkipSpaces

// FUNCTION: 0x00987360 GFxSGMLParser<wchar_t>::SkipComment

// FUNCTION: 0x00987410 GFxSGMLParser<wchar_t>::SkipAttribute

// FUNCTION: 0x00987570 GFxSGMLParser<wchar_t>::ParseName

// FUNCTION: 0x00987690 GFxTextParagraph::GetIterator

// FUNCTION: 0x009876B0 GFxTextParagraph::FormatRunIterator::FormatRunIterator

// FUNCTION: 0x00987770
const GFxTextParagraph::StyledTextRun &GFxTextParagraph::FormatRunIterator::operator*()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType &fmtRangeVar = *FormatIterator;
        GASSERT(fmtRangeVar.Index >= 0);
        if (CurTextIndex < (UPInt)fmtRangeVar.Index)
        {

            return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, fmtRangeVar.Index - CurTextIndex,
                                   NULL);
        }
        else
        {
            GASSERT(fmtRangeVar.Index >= 0 && UPInt(fmtRangeVar.Index) == CurTextIndex);
            return PlaceHolder.Set(pText->ToWStr() + fmtRangeVar.Index, fmtRangeVar.Index, fmtRangeVar.Length,
                                   fmtRangeVar.GetData());
        }
    }
    return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex, NULL);
}

// FUNCTION: 0x00987800 GFxTextParagraph::FormatRunIterator::operator++

// FUNCTION: 0x00987850
void GFxTextParagraph::FormatRunIterator::SetTextPos(UPInt newTextPosArg)
{
    while (!IsFinished())
    {
        const GFxTextParagraph::StyledTextRun &stRunVar = *(*this);

        if (stRunVar.Index >= (SPInt)newTextPosArg)
            break;
        operator++();
    }
}

// FUNCTION: 0x00987890
GFxTextParagraph::CharactersIterator::CharactersIterator(const GFxTextParagraph *paragraphArg, UPInt indexArg)
    : pFormatInfo(&paragraphArg->FormatInfo), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(indexArg)),
      pText(&paragraphArg->Text), CurTextIndex(indexArg)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains(indexArg) && (SInt)indexArg > FormatIterator->Index)
        {
            ++FormatIterator;
        }
    }
}

// FUNCTION: 0x00987910 GFxTextParagraph::CharactersIterator::operator*

// FUNCTION: 0x009879C0
void GFxTextParagraph::CharactersIterator::operator++()
{
    if (!IsFinished())
    {
        ++CurTextIndex;
        if (!FormatIterator.IsFinished())
        {
            const TextFormatRunType &fmtRangeVar = *FormatIterator;
            GASSERT(fmtRangeVar.Index >= 0);
            if (CurTextIndex >= UPInt(fmtRangeVar.NextIndex()))
            {
                ++FormatIterator;
            }
        }
    }
    else
        CurTextIndex = pText->GetSize();
}

// FUNCTION: 0x00987A10 GFxTextParagraph::CharactersIterator::operator+=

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

// FUNCTION: 0x00987AF0
GFxString GFxStyledText::GetHtml() const
{
    GFxString retStrVar;
    ParagraphsIterator araIterVar = GetParagraphIterator();
    for (UPInt npVar = 0, nnVar = Paragraphs.size(); !araIterVar.IsFinished(); ++araIterVar, ++npVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        if (npVar + 1 == nnVar && paraVar->GetLength() == 0)
            continue;
        retStrVar += "<TEXTFORMAT";
        GASSERT(paraVar->GetFormat());
        const GFxTextParagraphFormat &araFormatVar = *paraVar->GetFormat();
        if (araFormatVar.IsIndentSet())
        {
            retStrVar += " INDENT=\"";
            char bufVar[20];
            gfc_sprintf(bufVar, 20, "%d\"", araFormatVar.GetIndent());
            retStrVar += bufVar;
        }
        if (araFormatVar.IsBlockIndentSet())
        {
            retStrVar += " BLOCKINDENT=\"";
            char bufVar[20];
            gfc_sprintf(bufVar, 20, "%d\"", araFormatVar.GetBlockIndent());
            retStrVar += bufVar;
        }
        if (araFormatVar.IsLeftMarginSet())
        {
            retStrVar += " LEFTMARGIN=\"";
            char bufVar[20];
            gfc_sprintf(bufVar, 20, "%d\"", araFormatVar.GetLeftMargin());
            retStrVar += bufVar;
        }
        if (araFormatVar.IsRightMarginSet())
        {
            retStrVar += " RIGHTMARGIN=\"";
            char bufVar[20];
            gfc_sprintf(bufVar, 20, "%d\"", araFormatVar.GetRightMargin());
            retStrVar += bufVar;
        }
        if (araFormatVar.IsLeadingSet())
        {
            retStrVar += " LEADING=\"";
            char bufVar[20];
            gfc_sprintf(bufVar, 20, "%d\"", araFormatVar.GetLeading());
            retStrVar += bufVar;
        }
        if (araFormatVar.IsTabStopsSet())
        {
            retStrVar += " TABSTOPS=\"";
            UInt nVar;
            const UInt *tabStopsVar = araFormatVar.GetTabStops(&nVar);
            for (UInt iVar = 0; iVar < nVar; ++iVar)
            {
                char bufVar[20];
                if (iVar > 0)
                    retStrVar += ",";
                gfc_sprintf(bufVar, 20, "%d", tabStopsVar[iVar]);
                retStrVar += bufVar;
            }
            retStrVar += "\"";
        }
        retStrVar += "><";
        if (!araFormatVar.IsBullet())
            retStrVar += "P";
        else
            retStrVar += "LI";
        retStrVar += " ALIGN=\"";
        switch (araFormatVar.GetAlignment())
        {
        case GFxTextParagraphFormat::Align_Left:
            retStrVar += "LEFT";
            break;
        case GFxTextParagraphFormat::Align_Right:
            retStrVar += "RIGHT";
            break;
        case GFxTextParagraphFormat::Align_Center:
            retStrVar += "CENTER";
            break;
        case GFxTextParagraphFormat::Align_Justify:
            retStrVar += "JUSTIFY";
            break;
        }
        retStrVar += "\">";
        GFxTextParagraph::FormatRunIterator itVar = paraVar->GetIterator();
        for (; !itVar.IsFinished(); ++itVar)
        {
            const GFxTextParagraph::StyledTextRun &runVar = *itVar;
            if (runVar.Length == 1 && runVar.pText[0] == NewLineChar())
                break;

            bool isImageTagVar = false;
            if (runVar.pFormat)
            {
                GPtr<GFxTextHTMLImageTagDesc> imageVar = runVar.pFormat->GetImageDesc();
                GASSERT(!imageVar || runVar.pFormat->IsImageDescSet());
                if (imageVar)
                {
                    if (imageVar)
                    {
                        isImageTagVar = true;
                        retStrVar += "<IMG SRC=\"";

                        retStrVar += imageVar->Url;
                        retStrVar += "\"";
                        if (imageVar->ScreenWidth > 0)
                        {
                            retStrVar += " WIDTH=\"";
                            char bufVar[20];
                            gfc_sprintf(bufVar, 20, "%d\"", TwipsToPixels(imageVar->ScreenWidth));
                            retStrVar += bufVar;
                        }
                        if (imageVar->ScreenHeight > 0)
                        {
                            retStrVar += " HEIGHT=\"";
                            char bufVar[20];
                            gfc_sprintf(bufVar, 20, "%d\"", TwipsToPixels(imageVar->ScreenHeight));
                            retStrVar += bufVar;
                        }
                        if (imageVar->VSpace != 0)
                        {
                            retStrVar += " VSPACE=\"";
                            char bufVar[20];
                            gfc_sprintf(bufVar, 20, "%d\"", TwipsToPixels(imageVar->VSpace));
                            retStrVar += bufVar;
                        }
                        if (imageVar->HSpace != 0)
                        {
                            retStrVar += " HSPACE=\"";
                            char bufVar[20];
                            gfc_sprintf(bufVar, 20, "%d\"", TwipsToPixels(imageVar->HSpace));
                            retStrVar += bufVar;
                        }
                        if (!imageVar->Id.IsEmpty())
                        {
                            retStrVar += " ID=\"";
                            retStrVar += imageVar->Id;
                            retStrVar += "\"";
                        }
                        retStrVar += " ALIGN=\"";
                        switch (imageVar->Alignment)
                        {
                        case GFxStyledText::HTMLImageTagInfo::Align_Left:
                            retStrVar += "left";
                            break;
                        case GFxStyledText::HTMLImageTagInfo::Align_Right:
                            retStrVar += "right";
                            break;
                        case GFxStyledText::HTMLImageTagInfo::Align_BaseLine:
                            retStrVar += "baseline";
                            break;
                        default:
                            break;
                        }
                        retStrVar += "\">";
                    }
                }
                else
                {
                    retStrVar += "<FONT";
                    if (runVar.pFormat->IsFontListSet())
                    {
                        retStrVar += " FACE=\"";
                        retStrVar += runVar.pFormat->GetFontList();
                        retStrVar += "\"";
                    }
                    if (runVar.pFormat->IsFontSizeSet())
                    {
                        retStrVar += " SIZE=\"";
                        char bufVar[20];
                        gfc_sprintf(bufVar, 20, "%d\"", (UInt)runVar.pFormat->GetFontSize());
                        retStrVar += bufVar;
                    }
                    if (runVar.pFormat->IsColorSet())
                    {
                        retStrVar += " COLOR=\"#";
                        char bufVar[20];
                        gfc_sprintf(bufVar, 20, "%.6X\"", (runVar.pFormat->GetColor32() & 0xFFFFFFu));
                        retStrVar += bufVar;
                    }
                    if (runVar.pFormat->IsLetterSpacingSet())
                    {
                        retStrVar += " LETTERSPACING=\"";
                        char bufVar[20];
                        gfc_sprintf(bufVar, 20, "%f\"", runVar.pFormat->GetLetterSpacing());
                        retStrVar += bufVar;
                    }
                    if (runVar.pFormat->IsAlphaSet())
                    {
                        retStrVar += " ALPHA=\"#";
                        char bufVar[20];
                        gfc_sprintf(bufVar, 20, "%.2X\"", (runVar.pFormat->GetAlpha() & 0xFFu));
                        retStrVar += bufVar;
                    }
                    retStrVar += " KERNING=\"";
                    retStrVar += (runVar.pFormat->IsKerning()) ? "1" : "0";
                    retStrVar += "\"";

                    retStrVar += ">";
                    if (runVar.pFormat->IsUrlSet())
                    {
                        retStrVar += "<A HREF=\"";
                        retStrVar += runVar.pFormat->GetUrl();
                        retStrVar += "\">";
                    }

                    if (runVar.pFormat->IsBold())
                        retStrVar += "<B>";
                    if (runVar.pFormat->IsItalic())
                        retStrVar += "<I>";
                    if (runVar.pFormat->IsUnderline())
                        retStrVar += "<U>";
                }
            }

            if (!isImageTagVar)
            {
                for (UPInt iVar = 0; iVar < runVar.Length; ++iVar)
                {
                    if (runVar.pText[iVar] == NewLineChar() || runVar.pText[iVar] == '\0')
                        continue;
                    switch (runVar.pText[iVar])
                    {
                    case '<':
                        retStrVar += "&lt;";
                        break;
                    case '>':
                        retStrVar += "&gt;";
                        break;
                    case '&':
                        retStrVar += "&amp;";
                        break;
                    case '\"':
                        retStrVar += "&quot;";
                        break;
                    case '\'':
                        retStrVar += "&apos;";
                        break;
                    case GFX_NBSP_CHAR_CODE:
                        retStrVar += "&nbsp;";
                        break;
                    default:
                        retStrVar.AppendChar(runVar.pText[iVar]);
                    }
                }
                if (runVar.pFormat)
                {
                    if (runVar.pFormat->IsUnderline())
                        retStrVar += "</U>";
                    if (runVar.pFormat->IsItalic())
                        retStrVar += "</I>";
                    if (runVar.pFormat->IsBold())
                        retStrVar += "</B>";
                    if (runVar.pFormat->IsUrlSet())
                        retStrVar += "</A>";
                    retStrVar += "</FONT>";
                }
            }
        }

        retStrVar += "</";
        if (!araFormatVar.IsBullet())
            retStrVar += "P";
        else
            retStrVar += "LI";
        retStrVar += "></TEXTFORMAT>";
    }
    return retStrVar;
}

// FUNCTION: 0x009884B0
UPInt GFxStyledText::GetLength() const
{
    UPInt lengthVar = 0;
    ParagraphsIterator araIterVar = GetParagraphIterator();
    for (; !araIterVar.IsFinished(); ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        lengthVar += paraVar->GetLength();
    }
    return lengthVar;
}

// FUNCTION: 0x009884F0
GFxString GFxStyledText::GetText() const
{
    GFxString retStrVar;
    ParagraphsIterator araIterVar = GetParagraphIterator();
    for (; !araIterVar.IsFinished(); ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        const wchar_t *strVar = paraVar->GetText();
        retStrVar.AppendString(strVar, paraVar->GetLength());
    }
    return retStrVar;
}

// FUNCTION: 0x00988540
void GFxStyledText::GetText(GFxWStringBuffer *pBufferArg) const
{
    GASSERT(pBufferArg);

    pBufferArg->Resize(GetLength() + 1);

    ParagraphsIterator araIterVar = GetParagraphIterator();
    UPInt oldSzVar = 0;
    for (; !araIterVar.IsFinished(); ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        const wchar_t *strVar = paraVar->GetText();
        UPInt araLenVar = paraVar->GetLength();
        memcpy(pBufferArg->GetBuffer() + oldSzVar, strVar, sizeof(wchar_t) * araLenVar);
        oldSzVar += araLenVar;
    }
    (*pBufferArg)[oldSzVar] = '\0';
}

// FUNCTION: 0x009885E0 GFxTextParagraph::CharactersIterator::operator=

// FUNCTION: 0x00988640 std::garray_base<GRangeData<GPtr<GFxTextFormat> >,std::garray<GRangeData<GPtr<GFxTextFormat> > > >::operator=

// FUNCTION: 0x009886C0 GRangeDataArray<GPtr<GFxTextFormat> >::ExpandRange

// FUNCTION: 0x00988750 GFxSGMLParser<char>::GetNext

// FUNCTION: 0x009889E0 GFxSGMLParser<char>::GetNextAttribute

// FUNCTION: 0x00988AB0 GFxSGMLParser<char>::GetNextAttributeValue

// FUNCTION: 0x00988C80 GFxSGMLParser<char>::ParseStartElement

// FUNCTION: 0x00988D10 GFxSGMLParser<char>::ParseEndElement

// FUNCTION: 0x00988D80 GFxSGMLParser<char>::ParseContent

// FUNCTION: 0x00988F20 GFxSGMLParser<wchar_t>::GetNext

// FUNCTION: 0x009891C0 GFxSGMLParser<wchar_t>::GetNextAttribute

// FUNCTION: 0x00989290 GFxSGMLParser<wchar_t>::GetNextAttributeValue

// FUNCTION: 0x00989470 GFxSGMLParser<wchar_t>::ParseStartElement

// FUNCTION: 0x00989500 GFxSGMLParser<wchar_t>::ParseEndElement

// FUNCTION: 0x00989570 GFxSGMLParser<wchar_t>::ParseContent

// FUNCTION: 0x00989720 std::garray_base<GRangeData<GPtr<GFxTextFormat> >,std::garray<GRangeData<GPtr<GFxTextFormat> > > >::remove

// From src/ThirdParty_Scaleform/0x00989790_FUN_00989790.cpp
// FUNCTION: 0x00989790 std::garray_base<GRangeData<GPtr<GFxTextFormat> > >::insert
template <>
inline __declspec(noinline) void GTL::garray_base<
    GRangeData<GPtr<GFxTextFormat> >,
    GTL::garray<GRangeData<GPtr<GFxTextFormat> > > >::insert(UPInt index, const GRangeData<GPtr<GFxTextFormat> > &val)
{
    resize(Size_ + 1);
    if (index < Size_ - 1)
    {
        memmove(Buffer + index + 1, Buffer + index, sizeof(GRangeData<GPtr<GFxTextFormat> >) * (Size_ - 1 - index));
    }
    GTL::gconstruct<GRangeData<GPtr<GFxTextFormat> > >(Buffer + index, val);
}

SPInt GFxTextParagraph::TextBuffer::StrChr(const wchar_t *textArg, UPInt lengthArg, wchar_t cArg)
{
    for (UPInt iVar = 0; iVar < lengthArg; ++iVar)
    {
        GASSERT(textArg);
        if (textArg[iVar] == cArg)
            return (SPInt)iVar;
    }
    return -1;
}

void GFxTextParagraph::TextBuffer::StripTrailingNewLines()
{
    int lenVar = int(Size);

    if (lenVar > 0 && pText[lenVar - 1] == 0)
        --lenVar;
    for (int iVar = lenVar - 1; iVar >= 0 && (pText[iVar] == '\n' || pText[iVar] == '\r'); --iVar)
    {
        --Size;
        pText[iVar] = 0;
    }
}

void GFxTextParagraph::TextBuffer::AppendTrailingNull(GFxTextAllocator *allocatorArg)
{
    if (Size > 0 && Size < Allocated)
    {
        GASSERT(pText);
        pText[Size++] = '\0';
    }
    else
    {
        wchar_t *pVar = CreatePosition(allocatorArg, Size, 1);
        GASSERT(pVar);
        if (pVar)
            *pVar = '\0';
    }
}

GFxTextParagraph::FormatRunIterator GFxTextParagraph::GetIteratorAt(UPInt indexArg) const
{
    return FormatRunIterator(FormatInfo, Text, indexArg);
}

GFxTextFormat GFxTextParagraph::GetTextFormat(UPInt startPosArg, UPInt endPosArg) const
{
    FormatRunIterator itVar = GetIteratorAt(startPosArg);
    if (endPosArg < startPosArg)
        endPosArg = startPosArg;
    SPInt lengthVar = (endPosArg == GFC_MAX_UPINT) ? GFC_MAX_SPINT : endPosArg - startPosArg;
    GFxTextFormat finalTextFmtVar;
    UInt iVar = 0;
    while (lengthVar > 0 && !itVar.IsFinished())
    {
        const StyledTextRun &runVar = *itVar;

        if (runVar.pFormat)
        {
            if (iVar++ == 0)
                finalTextFmtVar = *runVar.pFormat;
            else
                finalTextFmtVar = runVar.pFormat->Intersection(finalTextFmtVar);
        }

        lengthVar -= runVar.Length;
        ++itVar;
    }
    return finalTextFmtVar;
}

void GFxTextParagraph::AppendPlainText(GFxTextAllocator *allocatorArg, const wchar_t *strArg, UPInt lengthArg)
{
    if (lengthArg > 0)
    {
        if (lengthArg == GFC_MAX_UPINT)
            lengthArg = TextBuffer::StrLen(strArg);
        wchar_t *pVar = CreatePosition(allocatorArg, GetLength(), lengthArg);
        GASSERT(pVar);

        if (pVar)
        {
            memcpy(pVar, strArg, lengthArg * sizeof(wchar_t));
            ++ModCounter;
        }
    }
}

void GFxTextParagraph::AppendPlainText(GFxTextAllocator *allocatorArg, const char *utf8strArg, UPInt utf8StrSizeArg)
{
    if (utf8StrSizeArg > 0)
    {
        UPInt lengthVar;
        if (utf8StrSizeArg == GFC_MAX_UPINT)
            lengthVar = (UPInt)GUTF8Util::GetLength(utf8strArg);
        else
            lengthVar = (UPInt)GUTF8Util::GetLength(utf8strArg, (SPInt)utf8StrSizeArg);
        wchar_t *pVar = CreatePosition(allocatorArg, GetLength(), lengthVar);
        GASSERT(pVar);

        if (pVar)
        {
            GUTF8Util::DecodeString(pVar, utf8strArg, lengthVar);
            ++ModCounter;
        }
    }
}

void GFxTextParagraph::InsertString(GFxTextAllocator *allocatorArg, const wchar_t *strArg, UPInt osArg, UPInt lengthArg,
                                    const GFxTextFormat *newFmtArg)
{
    if (lengthArg > 0)
    {
        if (lengthArg == GFC_MAX_UPINT)
            lengthArg = TextBuffer::StrLen(strArg);
        wchar_t *pVar = CreatePosition(allocatorArg, osArg, lengthArg);
        GASSERT(pVar);
        if (pVar)
        {
            memcpy(pVar, strArg, lengthArg * sizeof(wchar_t));
            if (newFmtArg)
            {

                FormatInfo.SetRange(osArg, lengthArg, const_cast<GFxTextFormat *>(newFmtArg));
            }

            SetTermNullFormat();
            ++ModCounter;
        }
    }
}

void GFxTextParagraph::Copy(GFxTextAllocator *allocatorArg, const GFxTextParagraph &srcParaArg, UPInt startSrcIndexArg,
                            UPInt startDestIndexArg, UPInt lengthArg)
{
    if (lengthArg > 0)
    {
        InsertString(allocatorArg, srcParaArg.GetText() + startSrcIndexArg, startDestIndexArg, lengthArg);

        FormatRunIterator fmtItVar = srcParaArg.GetIteratorAt(startSrcIndexArg);
        UPInt remainingLenVar = lengthArg;
        for (; !fmtItVar.IsFinished() && remainingLenVar > 0; ++fmtItVar)
        {
            const GFxTextParagraph::StyledTextRun &runVar = *fmtItVar;

            SPInt idxVar;
            UPInt lenVar;
            if (runVar.Index < SPInt(startSrcIndexArg))
            {
                idxVar = 0;
                lenVar = runVar.Length - (startSrcIndexArg - runVar.Index);
            }
            else
            {
                idxVar = runVar.Index - startSrcIndexArg;
                lenVar = runVar.Length;
            }
            lenVar = GTL::gpmin(lenVar, remainingLenVar);
            if (runVar.pFormat)
            {
                FormatInfo.SetRange(startDestIndexArg + idxVar, lenVar, runVar.pFormat);
            }
            remainingLenVar -= lenVar;
        }
        SetTermNullFormat();
        ++ModCounter;
    }
}

GFxTextParagraph::FormatRunIterator &GFxTextParagraph::FormatRunIterator::operator=(
    const GFxTextParagraph::FormatRunIterator &origArg)
{
    FormatIterator = origArg.FormatIterator;
    pFormatInfo = origArg.pFormatInfo;
    pText = origArg.pText;
    CurTextIndex = origArg.CurTextIndex;
    return *this;
}

void GFxTextParagraph::FormatRunIterator::operator++()
{

    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType &fmtRangeVar = *FormatIterator;
        GASSERT(fmtRangeVar.Index >= 0);
        if (CurTextIndex < UPInt(fmtRangeVar.Index))
        {
            CurTextIndex = fmtRangeVar.Index;
        }
        else
        {
            GASSERT(UPInt(fmtRangeVar.Index) == CurTextIndex);
            CurTextIndex += fmtRangeVar.Length;

            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}

GFxTextParagraph::CharacterInfo &GFxTextParagraph::CharactersIterator::operator*()
{
    if (!IsFinished())
    {
        PlaceHolder.Character = *(pText->ToWStr() + CurTextIndex);
        PlaceHolder.Index = CurTextIndex;
        if (!FormatIterator.IsFinished())
        {
            const TextFormatRunType &fmtRangeVar = *FormatIterator;
            GASSERT(fmtRangeVar.Index >= 0);
            if (CurTextIndex < (UPInt)fmtRangeVar.Index)
            {

                PlaceHolder.pFormat = NULL;
            }
            else
            {
                GASSERT(fmtRangeVar.Contains(CurTextIndex));
                PlaceHolder.pFormat = fmtRangeVar.GetData();
            }
        }
        else
            PlaceHolder.pFormat = NULL;
    }
    else
    {
        PlaceHolder.Character = 0;
        PlaceHolder.Index = CurTextIndex;
        PlaceHolder.pFormat = NULL;
    }
    return PlaceHolder;
}

void GFxTextParagraph::CharactersIterator::operator+=(UPInt nArg)
{
    for (UPInt iVar = 0; iVar < nArg; ++iVar)
    {
        operator++();
    }
}

GFxStyledText::GFxStyledText() : Paragraphs(), RTFlags(0)
{
    pDefaultParagraphFormat = *new GFxTextParagraphFormat;
    pDefaultTextFormat = *new GFxTextFormat;
}

GFxTextParagraph *GFxStyledText::AppendCopyOfParagraph(const GFxTextParagraph &srcParaArg)
{
    UPInt szVar = Paragraphs.size();
    UPInt nextPosVar = 0;
    if (szVar > 0)
    {
        GFxTextParagraph *paraVar = Paragraphs[szVar - 1];
        GASSERT(paraVar);
        nextPosVar = paraVar->GetStartIndex() + paraVar->GetLength();
    }

    Paragraphs.append(GetAllocator()->AllocateParagraph(srcParaArg));

    szVar = Paragraphs.size();
    GFxTextParagraph *paraVar = Paragraphs[szVar - 1];
    GASSERT(paraVar);
    paraVar->SetStartIndex(nextPosVar);
    return paraVar;
}

GFxTextParagraph *GFxStyledText::InsertCopyOfParagraph(GFxStyledText::ParagraphsIterator &iterArg,
                                                       const GFxTextParagraph &srcParaArg)
{
    if (iterArg.IsFinished())
        return AppendCopyOfParagraph(srcParaArg);
    else
    {
        UPInt indexVar = UPInt(iterArg.get_index());
        UPInt nextPosVar = 0;
        if (indexVar > 0)
        {
            GFxTextParagraph *paraVar = Paragraphs[indexVar - 1];
            GASSERT(paraVar);
            nextPosVar = paraVar->GetStartIndex() + paraVar->GetLength();
        }

        Paragraphs.insert(indexVar, GetAllocator()->AllocateParagraph(srcParaArg));

        GFxTextParagraph *paraVar = Paragraphs[indexVar];
        GASSERT(paraVar);
        paraVar->SetStartIndex(nextPosVar);
        return paraVar;
    }
}

// FUNCTION: 0x00989810 GFxTextFormat::GFxTextFormat

GFxTextParagraph::TextBuffer::~TextBuffer()
{

    GASSERT(pText == NULL && Size == 0 && Allocated == 0);
}

// FUNCTION: 0x009898A0 GFxTextParagraph::GetIteratorAt

wchar_t *GFxStyledText::CreatePosition(UPInt osArg, UPInt lengthArg)
{
    GUNUSED2(osArg, lengthArg);
    return 0;
}

// FUNCTION: 0x009898C0
wchar_t *GFxTextParagraph::CreatePosition(GFxTextAllocator *allocatorArg, UPInt osArg, UPInt lengthArg)
{
    if (lengthArg == 0)
        return NULL;
    wchar_t *pVar = Text.CreatePosition(allocatorArg, osArg, lengthArg);
    GASSERT(pVar);
    FormatInfo.ExpandRange(osArg, lengthArg);
    ++ModCounter;
    return pVar;
}

// FUNCTION: 0x00989900
void GFxStyledText::GetText(GFxWStringBuffer *pBufferArg, UPInt startPosArg, UPInt endPosArg) const
{
    GASSERT(endPosArg >= startPosArg);
    GASSERT(pBufferArg);

    if (endPosArg == GFC_MAX_UPINT)
        endPosArg = GetLength();
    UPInt lenVar = endPosArg - startPosArg;

    pBufferArg->Resize(lenVar + 1);
    UPInt indexInParaVar = 0, remainedLenVar = lenVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    UPInt oldSizeVar = 0;
    for (; !araIterVar.IsFinished() && remainedLenVar > 0; ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt lenInParaVar = paraVar->GetLength() - indexInParaVar;
        if (lenInParaVar > remainedLenVar)
            lenInParaVar = remainedLenVar;
        const wchar_t *strVar = paraVar->GetText();

        memcpy(pBufferArg->GetBuffer() + oldSizeVar, strVar + indexInParaVar, sizeof(wchar_t) * lenInParaVar);
        oldSizeVar += lenInParaVar;

        indexInParaVar = 0;
        remainedLenVar -= lenInParaVar;
        GASSERT(((SPInt)remainedLenVar) >= 0);
    }
    (*pBufferArg)[oldSizeVar] = '\0';
}

// FUNCTION: 0x00989A00 std::garray_base<GFxStyledText::HTMLImageTagInfo>::push_back
template void GTL::garray_base<GFxStyledText::HTMLImageTagInfo, GFxStyledText::HTMLImageTagInfoArray>::push_back(
    const GFxStyledText::HTMLImageTagInfo &);

// FUNCTION: 0x00989A30 GFxSGMLStackElemDesc<wchar_t>::GFxSGMLStackElemDesc<wchar_t>

void GFxStyledText::OnTextInserting(UPInt startPosArg, UPInt lengthArg, const wchar_t *txtArg)
{
    GUNUSED3(startPosArg, lengthArg, txtArg);
}

// From src/ThirdParty_Scaleform/0x00989AE0_FUN_00989AE0.cpp
// FUNCTION: 0x00989AE0 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertBefore
template void GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertBefore(const GRangeData<GPtr<GFxTextFormat> > &);

// From src/ThirdParty_Scaleform/0x00989B00_FUN_00989B00.cpp
// FUNCTION: 0x00989B00 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertAfter
template void GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::InsertAfter(const GRangeData<GPtr<GFxTextFormat> > &);

// FUNCTION: 0x00989B20 GRangeDataArray<GPtr<GFxTextFormat> >::Iterator::Remove

// FUNCTION: 0x00989B40 GFxSGMLStackElemDesc<wchar_t>::GFxSGMLStackElemDesc<wchar_t>

// FUNCTION: 0x00989BD0 std::ghash_set::set_raw_capacity

// FUNCTION: 0x00989D30 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor> >::set_raw_capacity

// FUNCTION: 0x00989E90 GFxStyledText::GetAllocator

// FUNCTION: 0x00989F00
void GFxTextParagraph::Clear()
{
    Text.Clear();
    FormatInfo.RemoveAll();
    ++ModCounter;
}

// FUNCTION: 0x00989F20 GFxTextParagraph::GetTextFormat

// FUNCTION: 0x0098A030 GFxTextParagraph::GetTextFormatPtr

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

// FUNCTION: 0x0098A530
bool GFxStyledText::GetTextAndParagraphFormat(const GFxTextFormat **pdestTextFmtArg,
                                              const GFxTextParagraphFormat **pdestParaFmtArg, UPInt osArg)
{
    GASSERT(pdestParaFmtArg || pdestTextFmtArg);

    UPInt indexInParaVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(osArg, &indexInParaVar);
    const GFxTextParagraphFormat *paraFmtVar = NULL;
    const GFxTextFormat *textFmtVar = NULL;
    bool rvVar = false;
    if (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        textFmtVar = paraVar->GetTextFormatPtr(indexInParaVar);
        paraFmtVar = paraVar->GetFormat();
        rvVar = true;
    }
    if (textFmtVar == NULL)
        textFmtVar = pDefaultTextFormat;
    if (paraFmtVar == NULL)
        paraFmtVar = pDefaultParagraphFormat;
    if (pdestTextFmtArg)
        *pdestTextFmtArg = textFmtVar;
    if (pdestParaFmtArg)
        *pdestParaFmtArg = paraFmtVar;
    return rvVar;
}

// FUNCTION: 0x0098A5B0 GRangeDataArray<GPtr<GFxTextFormat>>::SetRange

// FUNCTION: 0x0098A980 GRangeDataArray<GPtr<GFxTextFormat>>::RemoveRange

// FUNCTION: 0x0098AC40 std::ghash_set<GFxTextFormat>::add<GFxTextFormatPtrWrapper<GFxTextFormat> >

// FUNCTION: 0x0098AD90 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor> >::add<GFxTextFormatPtrWrapper<GFxTextParagraphFormat> >

// FUNCTION: 0x0098AEE0
GFxTextParagraph::GFxTextParagraph(GFxTextAllocator *textAllocatorArg) : StartIndex(0), ModCounter(0)
{
    GASSERT(textAllocatorArg);
    UniqueId = textAllocatorArg->AllocateParagraphId();
}

// FUNCTION: 0x0098AF20
void GFxTextParagraph::SetTermNullFormat()
{
    if (HasTermNull())
    {
        UPInt lenVar = GetLength();
        FormatInfo.ExpandRange(lenVar, 1);
        FormatInfo.RemoveRange(lenVar + 1, 1);
    }
}

// FUNCTION: 0x0098AF50
void GFxTextParagraph::RemoveTermNull()
{
    if (HasTermNull())
    {
        FormatInfo.RemoveRange(GetLength(), 1);
        Text.StripTrailingNull();
    }
}

// FUNCTION: 0x0098AF80
void GFxTextParagraph::Remove(UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    UPInt lengthVar = (endPosArg == GFC_MAX_UPINT) ? GFC_MAX_UPINT : (UPInt)(endPosArg - startPosArg);
    if (lengthVar > 0)
    {
        Text.Remove(startPosArg, lengthVar);

        FormatInfo.RemoveRange(startPosArg, lengthVar);
        SetTermNullFormat();

        ++ModCounter;
    }
}

// FUNCTION: 0x0098AFC0
void GFxTextParagraph::Shrink(UPInt deltaArg)
{
    UPInt lenVar = Text.GetSize();
    deltaArg = GTL::gpmin(deltaArg, lenVar);
    Remove(lenVar - deltaArg, lenVar);
}

// FUNCTION: 0x0098AFE0 GRangeDataArray<GPtr<GFxTextFormat> >::SetRange

// FUNCTION: 0x0098B040 std::garray<GFxSGMLStackElemDesc<wchar_t> >::resize_impl

// FUNCTION: 0x0098B1F0 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextFormat>,GFxTextFormatPtrWrapper<GFxTextFormat>::HashFunctor> >::add<GFxTextFormat *>

// FUNCTION: 0x0098B390 std::ghash_set<GFxTextParagraphFormat>::add<GFxTextParagraphFormat *>

// FUNCTION: 0x0098B530
GFxTextParagraph *GFxTextAllocator::AllocateParagraph()
{
    return new GFxTextParagraph(this);
}

// FUNCTION: 0x0098B550 GFxTextParagraph::GFxTextParagraph

// FUNCTION: 0x0098B5C0 GFxTextParagraph::InsertString

// FUNCTION: 0x0098B650 std::ghash_set::set

// FUNCTION: 0x0098B710 std::ghash_set<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor,std::ghashset_cached_entry<GFxTextFormatPtrWrapper<GFxTextParagraphFormat>,GFxTextFormatPtrWrapper<GFxTextParagraphFormat>::HashFunctor> >::set<GFxTextParagraphFormat *>

// FUNCTION: 0x0098B7D0 GFxTextAllocator::AllocateTextFormat

// FUNCTION: 0x0098B850 GFxTextAllocator::AllocateParagraphFormat

// FUNCTION: 0x0098B8D0 GFxStyledText::ParagraphPtrWrapper::operator=

// FUNCTION: 0x0098B930 GFxTextAllocator::AllocateParagraph

// FUNCTION: 0x0098B960 GFxTextParagraph::SetTextFormat

// FUNCTION: 0x0098BC90 GFxTextParagraph::SetFormat

// FUNCTION: 0x0098BD20
void GFxTextParagraph::AppendTermNull(GFxTextAllocator *allocatorArg, const GFxTextFormat *defTextFmtArg)
{
    if (!HasTermNull())
    {
        UPInt osVar = GetLength();
        wchar_t *pVar = CreatePosition(allocatorArg, osVar, 1);
        GASSERT(pVar);
        if (pVar)
        {
            *pVar = '\0';
            GASSERT(FormatInfo.Count() || defTextFmtArg);
            if (FormatInfo.Count() == 0 && defTextFmtArg)
            {
                GPtr<GFxTextFormat> fmtVar = *allocatorArg->AllocateTextFormat(*defTextFmtArg);
                FormatInfo.SetRange(osVar, 1, fmtVar);
            }
        }
    }
}

// FUNCTION: 0x0098BD90 GFxTextParagraph::Copy

// FUNCTION: 0x0098BE70
void GFxStyledText::SetTextFormat(const GFxTextFormat &fmtArg, UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    UPInt indexInParaVar, endIndexInParaVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    UPInt runLenVar = endPosArg - startPosArg;
    while (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt araLengthVar = paraVar->GetLength();
        if (indexInParaVar + runLenVar > araLengthVar)
            endIndexInParaVar = indexInParaVar + araLengthVar - indexInParaVar;
        else
            endIndexInParaVar = indexInParaVar + runLenVar;

        if (endIndexInParaVar == araLengthVar && paraVar->HasTermNull())
        {
            ++endIndexInParaVar;
            if (runLenVar != GFC_MAX_UPINT)
                ++runLenVar;
        }

        paraVar->SetTextFormat(pTextAllocator, fmtArg, indexInParaVar, endIndexInParaVar);

        GASSERT(runLenVar >= (endIndexInParaVar - indexInParaVar));
        runLenVar -= (endIndexInParaVar - indexInParaVar);
        indexInParaVar = 0;
        ++araIterVar;
    }
    if (fmtArg.IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
}

// FUNCTION: 0x0098BF30
void GFxStyledText::SetParagraphFormat(const GFxTextParagraphFormat &fmtArg, UPInt startPosArg, UPInt endPosArg)
{
    GASSERT(endPosArg >= startPosArg);
    UPInt indexInParaVar, endIndexInParaVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    UPInt runLenVar = endPosArg - startPosArg;
    while (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        if (indexInParaVar == 0)
        {
            paraVar->SetFormat(pTextAllocator, fmtArg);
        }
        if (runLenVar == 0)
            break;
        UPInt araLengthVar = paraVar->GetLength();
        if (runLenVar > araLengthVar)
            endIndexInParaVar = indexInParaVar + araLengthVar - indexInParaVar;
        else
            endIndexInParaVar = indexInParaVar + runLenVar;
        GASSERT(runLenVar >= (endIndexInParaVar - indexInParaVar));
        runLenVar -= (endIndexInParaVar - indexInParaVar);
        indexInParaVar = 0;
        ++araIterVar;
    }

    CheckIntegrity();
}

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

// FUNCTION: 0x0098C0B0
void GFxStyledText::SetDefaultParagraphFormat(const GFxTextParagraphFormat &defaultParagraphFmtArg)
{
    pDefaultParagraphFormat = *GetAllocator()->AllocateParagraphFormat(defaultParagraphFmtArg);
    GASSERT(pDefaultParagraphFormat);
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

// FUNCTION: 0x0098C160 std::garray_base<GFxSGMLStackElemDesc<wchar_t>,std::garray<GFxSGMLStackElemDesc<wchar_t> > >::push_back

// FUNCTION: 0x0098C1B0 std::garray<GFxStyledText::ParagraphPtrWrapper>::resize_impl

// FUNCTION: 0x0098C2B0
void GFxStyledText::Clear()
{
    for (UPInt iVar = 0, nVar = Paragraphs.size(); iVar < nVar; ++iVar)
        Paragraphs[iVar]->FreeText(GetAllocator());
    Paragraphs.resize(0);
    ClearMayHaveUrl();
}

// FUNCTION: 0x0098C2F0 std::garray_base<GFxStyledText::ParagraphPtrWrapper>::insert

// FUNCTION: 0x0098C350 std::garray_base<GFxStyledText::ParagraphPtrWrapper,std::garray<GFxStyledText::ParagraphPtrWrapper> >::remove

// FUNCTION: 0x0098C3D0 GFxStyledText::AppendNewParagraph

// FUNCTION: 0x0098C4A0 GFxStyledText::AppendCopyOfParagraph

// FUNCTION: 0x0098C550
GFxTextParagraph *GFxStyledText::InsertNewParagraph(GFxStyledText::ParagraphsIterator &iterArg,
                                                    const GFxTextParagraphFormat *defParaFmtArg)
{
    if (iterArg.IsFinished())
        return AppendNewParagraph(defParaFmtArg);
    else
    {
        UPInt indexVar = UPInt(iterArg.get_index());
        UPInt nextPosVar = 0;
        if (indexVar > 0)
        {
            GFxTextParagraph *paraVar = Paragraphs[indexVar - 1];
            GASSERT(paraVar);
            nextPosVar = paraVar->GetStartIndex() + paraVar->GetLength();
        }

        {
            const ParagraphPtrWrapper paragraph(GetAllocator()->AllocateParagraph());
            Paragraphs.insert(indexVar, paragraph);
        }

        GFxTextParagraph *paraVar = Paragraphs[indexVar];
        GASSERT(paraVar);
        paraVar->SetFormat(pTextAllocator, (defParaFmtArg == NULL) ? *pDefaultParagraphFormat : *defParaFmtArg);
        paraVar->SetStartIndex(nextPosVar);
        return paraVar;
    }
}

// FUNCTION: 0x0098C630 GFxStyledText::InsertCopyOfParagraph

// FUNCTION: 0x0098C6F0
UPInt GFxStyledText::AppendString(const char *utf8StringArg, UPInt stringSizeArg, NewLinePolicy newLinePolicyArg,
                                  const GFxTextFormat *defTextFmtArg, const GFxTextParagraphFormat *defParaFmtArg)
{
    GASSERT(defTextFmtArg && defParaFmtArg);

    const char *beginVar = utf8StringArg;
    if (stringSizeArg == GFC_MAX_UPINT)
        stringSizeArg = gfc_strlen(utf8StringArg);
    const char *endVar = beginVar + stringSizeArg;

    UInt32 uniCharVar = 0;

    UPInt totalAppenededLenVar = 0;
    UPInt curOffsetVar;
    GFxTextParagraph *paraVar = GetLastParagraph();
    if (!paraVar)
        curOffsetVar = 0;
    else
        curOffsetVar = paraVar->GetStartIndex();

    OnTextInserting(curOffsetVar, stringSizeArg, utf8StringArg);

    UInt iVar = 0;
    do
    {
        UPInt osInParaVar;
        UPInt startOffsetVar = curOffsetVar;
        if (iVar++ > 0 || paraVar == NULL)
        {

            paraVar = AppendNewParagraph(defParaFmtArg);
            osInParaVar = 0;
            paraVar->SetStartIndex(startOffsetVar);
        }
        else
        {

            paraVar->RemoveTermNull();
            osInParaVar = paraVar->GetLength();
        }
        GASSERT(paraVar);
        UPInt araLengthVar = 0;
        const char *strVar = beginVar;
        UInt32 revUniCharVar = uniCharVar;
        for (uniCharVar = ~0u; strVar < endVar && uniCharVar != 0;)
        {
            UInt32 newUniCharVar = GUTF8Util::DecodeNextChar(&strVar);
            if (newLinePolicyArg == NLP_CompressCRLF && revUniCharVar == '\r' && araLengthVar == 0)
            {
                revUniCharVar = ~0u;
                if (newUniCharVar == '\n')
                {
                    ++beginVar;
                    continue;
                }
            }
            uniCharVar = newUniCharVar;
            if (uniCharVar == '\n' || uniCharVar == '\r')
                break;
            ++araLengthVar;
        }
        if (uniCharVar == '\n' || uniCharVar == '\r')
            ++araLengthVar;

        if (araLengthVar > 0)
        {
            wchar_t *wstrVar = paraVar->CreatePosition(pTextAllocator, osInParaVar, araLengthVar);

            strVar = beginVar;
            for (uniCharVar = ~0u; strVar < endVar && uniCharVar != 0;)
            {
                uniCharVar = GUTF8Util::DecodeNextChar(&strVar);
                if (uniCharVar == '\r' || uniCharVar == '\n')
                    uniCharVar = NewLineChar();
                *wstrVar++ = (wchar_t)uniCharVar;
                if (uniCharVar == NewLineChar())
                    break;
            }
            paraVar->SetTextFormat(pTextAllocator, *defTextFmtArg, osInParaVar, GFC_MAX_UPINT);
            beginVar = strVar;
            curOffsetVar += araLengthVar + osInParaVar;
            totalAppenededLenVar += araLengthVar;
        }
    } while (beginVar < endVar && uniCharVar != 0);

    if (uniCharVar == NewLineChar())
        paraVar = AppendNewParagraph(defParaFmtArg);

    paraVar->AppendTermNull(pTextAllocator, defTextFmtArg);

    if (defTextFmtArg->IsUrlSet())
        SetMayHaveUrl();

    CheckIntegrity();
    return totalAppenededLenVar;
}

// FUNCTION: 0x0098C950
UPInt GFxStyledText::AppendString(const wchar_t *strArg, UPInt lengthArg, NewLinePolicy newLinePolicyArg,
                                  const GFxTextFormat *defTextFmtArg, const GFxTextParagraphFormat *defParaFmtArg)
{
    GASSERT(defTextFmtArg && defParaFmtArg);

    UInt32 uniCharVar = 0;
    if (lengthArg == GFC_MAX_UPINT)
        lengthArg = gfc_wcslen(strArg);
    const wchar_t *endVar = strArg + lengthArg;

    UPInt curOffsetVar;
    GFxTextParagraph *paraVar = GetLastParagraph();
    if (!paraVar)
        curOffsetVar = 0;
    else
        curOffsetVar = paraVar->GetStartIndex();

    OnTextInserting(curOffsetVar, lengthArg, strArg);

    UPInt totalAppenededLenVar = 0;
    UInt iVar = 0;
    do
    {
        UPInt osInParaVar;
        UPInt startOffsetVar = curOffsetVar;
        if (iVar++ > 0 || paraVar == NULL)
        {

            paraVar = AppendNewParagraph(defParaFmtArg);
            osInParaVar = 0;
            paraVar->SetStartIndex(startOffsetVar);
        }
        else
        {

            paraVar->RemoveTermNull();
            osInParaVar = paraVar->GetLength();
        }
        UPInt araLengthVar = 0;

        if (newLinePolicyArg == NLP_CompressCRLF && uniCharVar == '\r' && strArg[0] == '\n')
        {
            ++strArg;
            --lengthArg;
            if (lengthArg == 0)
                break;
        }
        for (; araLengthVar < lengthArg; ++araLengthVar)
        {
            uniCharVar = strArg[araLengthVar];
            if (uniCharVar == '\n' || uniCharVar == '\r' || uniCharVar == '\0')
                break;
        }
        if (uniCharVar == '\n' || uniCharVar == '\r')
            ++araLengthVar;

        wchar_t *wstrVar = paraVar->CreatePosition(pTextAllocator, osInParaVar, araLengthVar);
        memcpy(wstrVar, strArg, araLengthVar * sizeof(wchar_t));
        strArg += araLengthVar;
        lengthArg -= araLengthVar;
        GASSERT(((SPInt)lengthArg) >= 0);

        if ((uniCharVar == '\n' || uniCharVar == '\r') && uniCharVar != NewLineChar())
        {

            UPInt lVar = paraVar->GetLength();
            if (lVar > 0)
            {
                wchar_t *pVar = paraVar->GetText();
                pVar[lVar - 1] = NewLineChar();
            }
            uniCharVar = NewLineChar();
        }
        paraVar->SetTextFormat(pTextAllocator, *defTextFmtArg, osInParaVar, GFC_MAX_UPINT);
        curOffsetVar += araLengthVar + osInParaVar;
        totalAppenededLenVar += araLengthVar;
    } while (strArg < endVar && uniCharVar != '\0');

    if (uniCharVar == NewLineChar())
        paraVar = AppendNewParagraph(defParaFmtArg);

    paraVar->AppendTermNull(pTextAllocator, defTextFmtArg);

    CheckIntegrity();
    return totalAppenededLenVar;
}

// FUNCTION: 0x0098CB70
void GFxStyledText::EnsureTermNull()
{
    GFxTextParagraph *paraVar = GetLastParagraph();
    if (!paraVar)
        paraVar = AppendNewParagraph();
    if (paraVar && !paraVar->HasNewLine())
    {
        paraVar->AppendTermNull(pTextAllocator, pDefaultTextFormat);
    }
}

// FUNCTION: 0x0098CBB0
void GFxStyledText::CopyStyledText(GFxStyledText *destArg, UPInt startPosArg, UPInt endPosArg) const
{
    GASSERT(endPosArg >= startPosArg);

    if (endPosArg == GFC_MAX_UPINT)
        endPosArg = GetLength();
    UPInt lenVar = endPosArg - startPosArg;
    UPInt indexInParaVar = 0, remainedLenVar = lenVar;
    destArg->Clear();
    destArg->OnTextInserting(startPosArg, lenVar, "");
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    if (!araIterVar.IsFinished())
    {

        if (indexInParaVar != 0)
        {
            GFxTextParagraph *srcParaVar = *araIterVar;
            GFxTextParagraph *destParaVar = destArg->AppendNewParagraph(srcParaVar->GetFormat());
            UPInt lenToCopyVar = srcParaVar->GetLength() - indexInParaVar;
            lenToCopyVar = GTL::gpmin(lenToCopyVar, lenVar);
            destParaVar->Copy(destArg->GetAllocator(), *srcParaVar, indexInParaVar, 0, lenToCopyVar);
            remainedLenVar -= lenToCopyVar;
            ++araIterVar;
        }
        for (; !araIterVar.IsFinished() && remainedLenVar > 0; ++araIterVar)
        {
            GFxTextParagraph *paraVar = *araIterVar;
            GASSERT(paraVar);
            UPInt lenInParaVar = paraVar->GetLength();
            if (lenInParaVar > remainedLenVar)
            {

                GFxTextParagraph *srcParaVar = *araIterVar;
                GFxTextParagraph *destParaVar = destArg->AppendNewParagraph(srcParaVar->GetFormat());
                destParaVar->Copy(destArg->GetAllocator(), *srcParaVar, 0, 0, remainedLenVar);
                break;
            }
            destArg->AppendCopyOfParagraph(*paraVar);
            remainedLenVar -= lenInParaVar;
            GASSERT(((SPInt)remainedLenVar) >= 0);
        }
    }

    GFxTextParagraph *lastParaVar = destArg->GetLastParagraph();
    if (lastParaVar && lastParaVar->HasNewLine())
    {
        destArg->AppendNewParagraph(lastParaVar->GetFormat());
    }

    destArg->EnsureTermNull();
    if (MayHaveUrl())
        destArg->SetMayHaveUrl();
    destArg->CheckIntegrity();
}

// FUNCTION: 0x0098CD20
UPInt GFxStyledText::InsertString(const wchar_t *strArg, UPInt osArg, UPInt lengthArg, NewLinePolicy newLinePolicyArg,
                                  const GFxTextFormat *defTextFmtArg, const GFxTextParagraphFormat *defParaFmtArg)
{
    if (lengthArg == 0)
        return 0;
    if (osArg > GetLength())
        osArg = GetLength();

    if (lengthArg == GFC_MAX_UPINT)
        lengthArg = GFxTextParagraph::TextBuffer::StrLen(strArg);

    OnTextInserting(osArg, lengthArg, strArg);

    UPInt indexInParaVar = 0;
    UPInt remainingSrcStrLenVar = lengthArg;
    SPInt newLineIdxVar;
    ParagraphsIterator araIterVar = GetNearestParagraphByIndex(osArg, &indexInParaVar);

    UPInt insLineLenVar;
    UPInt nextParaStartingPosVar = (!araIterVar.IsFinished()) ? (*araIterVar)->GetStartIndex() : 0;
    wchar_t uniCharVar = 0;
    UPInt totalInsertedLenVar = 0;

    do
    {
        if (araIterVar.IsFinished())
        {

            AppendNewParagraph(defParaFmtArg);
            araIterVar = GetParagraphIterator();
            indexInParaVar = 0;
        }
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        if (paraVar->IsEmpty())
        {

            paraVar->SetFormat(pTextAllocator, *defParaFmtArg);
        }

        insLineLenVar = 0;
        newLineIdxVar = -1;

        if (newLinePolicyArg == NLP_CompressCRLF && uniCharVar == '\r' && strArg[insLineLenVar] == '\n')
        {
            ++strArg;
            --remainingSrcStrLenVar;
            if (remainingSrcStrLenVar == 0)
                break;
        }

        for (; insLineLenVar < remainingSrcStrLenVar; ++insLineLenVar)
        {
            uniCharVar = strArg[insLineLenVar];
            if (uniCharVar == '\n' || uniCharVar == '\r')
            {
                newLineIdxVar = insLineLenVar;
                break;
            }
            else if (uniCharVar == '\0')
                break;
        }
        if (uniCharVar == '\n' || uniCharVar == '\r')
            ++insLineLenVar;

        if (newLineIdxVar != -1)
        {

            ParagraphsIterator newParaIterVar = araIterVar;
            ++newParaIterVar;
            GFxTextParagraph &newParaVar = *InsertNewParagraph(newParaIterVar, defParaFmtArg);

            newParaVar.SetFormat(paraVar->GetFormat());
            GASSERT(newParaVar.GetFormat());

            newParaVar.Copy(pTextAllocator, *paraVar, indexInParaVar, 0, paraVar->GetSize() - indexInParaVar);

            UPInt remLenVar = paraVar->GetSize();
            GASSERT(remLenVar >= indexInParaVar);
            remLenVar -= indexInParaVar;

            paraVar->InsertString(pTextAllocator, strArg, indexInParaVar, insLineLenVar, defTextFmtArg);

            if (remLenVar > 0)
            {

                paraVar->Shrink(remLenVar);
            }
        }
        else
        {

            paraVar->InsertString(pTextAllocator, strArg, indexInParaVar, insLineLenVar, defTextFmtArg);
        }

        if ((uniCharVar == '\r' || uniCharVar == '\n') && uniCharVar != NewLineChar())
        {
            wchar_t *txtVar = paraVar->GetText();
            GASSERT(txtVar[indexInParaVar + insLineLenVar - 1] == '\r' ||
                    txtVar[indexInParaVar + insLineLenVar - 1] == '\n');
            txtVar[indexInParaVar + insLineLenVar - 1] = NewLineChar();
        }

        GASSERT(remainingSrcStrLenVar >= insLineLenVar);
        remainingSrcStrLenVar -= insLineLenVar;
        strArg += insLineLenVar;
        totalInsertedLenVar += insLineLenVar;
        indexInParaVar = 0;
        paraVar->SetStartIndex(nextParaStartingPosVar);
        nextParaStartingPosVar += paraVar->GetSize();
        ++araIterVar;
    } while (remainingSrcStrLenVar > 0 && uniCharVar != '\0');

    for (; !araIterVar.IsFinished(); ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        paraVar->SetStartIndex(nextParaStartingPosVar);
        nextParaStartingPosVar += paraVar->GetSize();
    }

    EnsureTermNull();

    if (defTextFmtArg->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalInsertedLenVar;
}

// FUNCTION: 0x0098D040
UPInt GFxStyledText::InsertStyledText(const GFxStyledText &textArg, UPInt osArg, UPInt lengthArg)
{
    UPInt textLenVar = textArg.GetLength();
    if (lengthArg == GFC_MAX_UPINT || lengthArg > textLenVar)
        lengthArg = textLenVar;
    if (lengthArg == 0 || textArg.Paragraphs.size() == 0)
        return 0;
    OnTextInserting(osArg, lengthArg, "");

    UPInt indexInParaVar = 0;
    ParagraphsIterator destParaIterVar = GetNearestParagraphByIndex(osArg, &indexInParaVar);

    if (destParaIterVar.IsFinished())
    {

        AppendNewParagraph();
        destParaIterVar = GetParagraphIterator();
        indexInParaVar = 0;
    }

    UPInt nextParaStartingPosVar = (!destParaIterVar.IsFinished()) ? (*destParaIterVar)->GetStartIndex() : 0;
    if (textArg.Paragraphs.size() == 1)
    {

        GFxTextParagraph *destParaVar = *destParaIterVar;
        const GFxTextParagraph *srcParaVar = textArg.Paragraphs[0];
        GASSERT(srcParaVar && destParaVar);
        destParaVar->Copy(pTextAllocator, *srcParaVar, 0, indexInParaVar, srcParaVar->GetLength());
        if (indexInParaVar == 0)
            destParaVar->SetFormat(srcParaVar->GetFormat());

        nextParaStartingPosVar += destParaVar->GetSize();
        ++destParaIterVar;
    }
    else
    {
        UPInt remainedLenVar = lengthArg;
        ParagraphsIterator srcParaIterVar = textArg.GetParagraphIterator();
        GASSERT(!srcParaIterVar.IsFinished());

        GFxTextParagraph *paraVar = *destParaIterVar;
        ParagraphsIterator newParaIterVar = destParaIterVar;
        ++newParaIterVar;
        GFxTextParagraph &newParaVar = *InsertNewParagraph(newParaIterVar, paraVar->GetFormat());

        newParaVar.Copy(pTextAllocator, *paraVar, indexInParaVar, 0, paraVar->GetSize() - indexInParaVar);

        UPInt remLenVar = paraVar->GetSize();
        GASSERT(remLenVar >= indexInParaVar);
        remLenVar -= indexInParaVar;

        GFxTextParagraph *srcParaVar = *srcParaIterVar;
        GASSERT(srcParaVar);
        paraVar->Copy(pTextAllocator, *srcParaVar, 0, indexInParaVar, srcParaVar->GetLength());
        remainedLenVar -= srcParaVar->GetLength();
        GASSERT(((SPInt)remainedLenVar) >= 0);
        if (indexInParaVar == 0)
            paraVar->SetFormat(pTextAllocator, *srcParaVar->GetFormat());

        if (remLenVar > 0)
        {

            paraVar->Shrink(remLenVar);
        }
        nextParaStartingPosVar += paraVar->GetLength();

        ++destParaIterVar;
        ++srcParaIterVar;

        for (; !srcParaIterVar.IsFinished() && remainedLenVar > 0; ++srcParaIterVar, ++destParaIterVar)
        {
            const GFxTextParagraph *srcParaVar = *srcParaIterVar;
            GASSERT(srcParaVar);
            UPInt lenInParaVar = srcParaVar->GetLength();

            if (lenInParaVar > remainedLenVar || (lenInParaVar == remainedLenVar && !srcParaVar->HasNewLine()))
            {

                newParaVar.Copy(pTextAllocator, *srcParaVar, 0, 0, lenInParaVar);
                newParaVar.SetFormat(pTextAllocator, *srcParaVar->GetFormat());
                break;
            }
            InsertCopyOfParagraph(destParaIterVar, *srcParaVar);
            remainedLenVar -= lenInParaVar;
            nextParaStartingPosVar += lenInParaVar;
            GASSERT(((SPInt)remainedLenVar) >= 0);
        }

        newParaVar.SetStartIndex(nextParaStartingPosVar);
        nextParaStartingPosVar += newParaVar.GetLength();
        ++destParaIterVar;
    }

    for (; !destParaIterVar.IsFinished(); ++destParaIterVar)
    {
        GFxTextParagraph *paraVar = *destParaIterVar;
        GASSERT(paraVar);
        if (paraVar->GetStartIndex() == nextParaStartingPosVar)
            break;
        paraVar->SetStartIndex(nextParaStartingPosVar);
        nextParaStartingPosVar += paraVar->GetSize();
    }
    EnsureTermNull();
    if (textArg.MayHaveUrl())
        SetMayHaveUrl();
    CheckIntegrity();
    return lengthArg;
}

// FUNCTION: 0x0098D360 GFxStyledText::AppendString

// FUNCTION: 0x0098D380 GFxStyledText::AppendString
UPInt (GFxStyledText::*EmitStyledTextAppendString())(const wchar_t *, UPInt, const GFxTextFormat *,
                                                     const GFxTextParagraphFormat *)
{
    return &GFxStyledText::AppendString;
}

// FUNCTION: 0x0098D3A0 GFxStyledText::~GFxStyledText

// FUNCTION: 0x0098D410
GFxStyledText::GFxStyledText(GFxTextAllocator *allocatorArg) : pTextAllocator(allocatorArg), Paragraphs(), RTFlags(0)
{
    GASSERT(allocatorArg);
    pDefaultParagraphFormat = *allocatorArg->AllocateParagraphFormat(GFxTextParagraphFormat());
    pDefaultTextFormat = *allocatorArg->AllocateTextFormat(GFxTextFormat());
}

// FUNCTION: 0x0098D550
UPInt GFxStyledText::AppendString(const char *utf8StringArg, UPInt stringSizeArg, NewLinePolicy newLinePolicyArg)
{
    GASSERT(GetDefaultTextFormat() && GetDefaultParagraphFormat());
    return AppendString(utf8StringArg, stringSizeArg, newLinePolicyArg, GetDefaultTextFormat(),
                        GetDefaultParagraphFormat());
}

// FUNCTION: 0x0098D570
UPInt GFxStyledText::AppendString(const wchar_t *strArg, UPInt lengthArg, NewLinePolicy newLinePolicyArg)
{
    GASSERT(GetDefaultTextFormat() && GetDefaultParagraphFormat());
    return AppendString(strArg, lengthArg, newLinePolicyArg, GetDefaultTextFormat(), GetDefaultParagraphFormat());
}

// FUNCTION: 0x0098D590
void GFxStyledText::SetText(const char *utf8StringArg, UPInt stringSizeArg)
{
    Clear();
    AppendString(utf8StringArg, stringSizeArg);
}

// FUNCTION: 0x0098D5B0
void GFxStyledText::SetText(const wchar_t *strArg, UPInt lengthArg)
{
    Clear();
    AppendString(strArg, lengthArg);
}

// FUNCTION: 0x0098D5D0 GFxStyledText::CopyStyledText

// FUNCTION: 0x0098D620
UPInt GFxStyledText::InsertString(const wchar_t *strArg, UPInt osArg, UPInt lengthArg, NewLinePolicy newLinePolicyArg)
{
    return InsertString(strArg, osArg, lengthArg, newLinePolicyArg, GetDefaultTextFormat(),
                        GetDefaultParagraphFormat());
}

// FUNCTION: 0x0098D650 GFxStyledText::RemoveParagraph

// FUNCTION: 0x0098D690
void GFxStyledText::Remove(UPInt startPosArg, UPInt lengthArg)
{
    if (lengthArg == GFC_MAX_UPINT)
        lengthArg = GetLength();

    OnTextRemoving(startPosArg, lengthArg);

    UPInt indexInParaVar;
    ParagraphsIterator araIterVar = GetParagraphByIndex(startPosArg, &indexInParaVar);
    GFxTextParagraph *prevParaVar = NULL;

    UPInt remainingLenVar = lengthArg;
    bool needUniteParasVar = false;

    if (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);

        UPInt lengthInParaVar = GTL::gpmin(remainingLenVar, paraVar->GetSize() - indexInParaVar);
        if (lengthInParaVar <= paraVar->GetSize())
        {
            needUniteParasVar = (indexInParaVar + lengthInParaVar >= paraVar->GetSize());
            prevParaVar = *araIterVar;
            paraVar->Remove(indexInParaVar, indexInParaVar + lengthInParaVar);
            remainingLenVar -= lengthInParaVar;
            ++araIterVar;
        }
    }

    while (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        UPInt araLenVar = paraVar->GetSize();
        if (remainingLenVar >= araLenVar)
        {
            RemoveParagraph(araIterVar, paraVar);
            remainingLenVar -= araLenVar;
        }
        else if (prevParaVar)
        {
            if (needUniteParasVar)
            {

                UPInt insPosVar = prevParaVar->GetSize();
                UPInt insLenVar = araLenVar - remainingLenVar;
                prevParaVar->Copy(pTextAllocator, *paraVar, remainingLenVar, insPosVar, insLenVar);

                RemoveParagraph(araIterVar, paraVar);
                needUniteParasVar = false;
            }
            break;
        }
        else
            break;
        if (remainingLenVar == 0)
            break;
    }
    if (!araIterVar.IsFinished())
    {
        GFxTextParagraph *paraVar = *araIterVar;
        if (paraVar->GetSize() == 0)
        {
            RemoveParagraph(araIterVar, paraVar);
        }
        else if (prevParaVar && needUniteParasVar)
        {

            UPInt araLenVar = paraVar->GetSize();
            UPInt insPosVar = prevParaVar->GetSize();
            UPInt insLenVar = araLenVar;
            prevParaVar->Copy(pTextAllocator, *paraVar, 0, insPosVar, insLenVar);

            RemoveParagraph(araIterVar, paraVar);
        }
    }

    for (; !araIterVar.IsFinished(); ++araIterVar)
    {
        GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        paraVar->SetStartIndex(paraVar->GetStartIndex() - lengthArg);
    }
    EnsureTermNull();
    CheckIntegrity();
}

// FUNCTION: 0x0098D850 GFxStyledText::ParseHtmlImpl<char>

// FUNCTION: 0x0098F010 GFxStyledText::ParseHtmlImpl<wchar_t>

// FUNCTION: 0x009907E0
bool GFxStyledText::ParseHtml(const char *htmlArg, UPInt htmlSizeArg, HTMLImageTagInfoArray *imgInfoArrArg,
                              bool multilineArg, bool condenseWhiteArg, const GFxTextStyleManager *styleMgrArg)
{
    return ParseHtmlImpl(htmlArg, htmlSizeArg, imgInfoArrArg, multilineArg, condenseWhiteArg, styleMgrArg);
}

// FUNCTION: 0x009907F0
bool GFxStyledText::ParseHtml(const wchar_t *htmlArg, UPInt htmlSizeArg, HTMLImageTagInfoArray *imgInfoArrArg,
                              bool multilineArg, bool condenseWhiteArg, const GFxTextStyleManager *styleMgrArg)
{
    return ParseHtmlImpl(htmlArg, htmlSizeArg, imgInfoArrArg, multilineArg, condenseWhiteArg, styleMgrArg);
}

// FUNCTION: 0x00984D90 GFxString::CompareNoCase
