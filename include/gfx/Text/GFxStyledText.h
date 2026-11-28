#ifndef INC_TEXT_GFXSTYLEDTEXT_H
#define INC_TEXT_GFXSTYLEDTEXT_H

#include "GFxTextCore.h"
#include "GFxSGMLParser.h"

#ifndef GFC_NO_CSS_SUPPORT
#include "GFxStyleSheet.h"
#else
class GFxTextStyleManager;
#endif

#define GFX_NBSP_CHAR_CODE 160

class GFxTextParagraph : public GNewOverrideBase
{
    friend class GFxStyledText;
    friend class GFxTextCompositionString;

    typedef GRangeDataArray<GPtr<GFxTextFormat> > TextFormatArrayType;
    typedef GRangeData<GPtr<GFxTextFormat> > TextFormatRunType;

    class TextBuffer
    {
        wchar_t *pText;
        UPInt Size;
        UPInt Allocated;

        TextBuffer(const TextBuffer &)
        {
            GASSERT(0);
        }

      public:
        TextBuffer() : pText(0), Size(0), Allocated(0)
        {
        }
        TextBuffer(const TextBuffer &o, GFxTextAllocator *pallocator);

        ~TextBuffer();

        wchar_t *ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const
        {
            return Size;
        }
        UPInt GetLength() const;
        const wchar_t *GetCharPtrAt(UPInt pos) const;

        void SetString(GFxTextAllocator *pallocator, const char *putf8Str, UPInt utf8length = GFC_MAX_UPINT);
        void SetString(GFxTextAllocator *pallocator, const wchar_t *pstr, UPInt length = GFC_MAX_UPINT);
        wchar_t *CreatePosition(GFxTextAllocator *pallocator, UPInt pos, UPInt length);
        void Remove(UPInt pos, UPInt length);
        void Clear()
        {
            Size = 0;
        }
        void Free(GFxTextAllocator *pallocator);

        SPInt StrChr(wchar_t cArg)
        {
            return StrChr(pText, GetLength(), cArg);
        }
        void StripTrailingNewLines();
        void StripTrailingNull();
        void AppendTrailingNull(GFxTextAllocator *pallocator);

        static SPInt StrChr(const wchar_t *ptext, UPInt length, wchar_t c);
        static UPInt StrLen(const wchar_t *ptext);
    };

    void SetStartIndex(UPInt iArg)
    {
        StartIndex = iArg;
    }

    GFxTextFormat *GetTextFormatPtr(UPInt pos) const;
    void SetFormat(const GFxTextParagraphFormat *pfmt);

    void AppendTermNull(GFxTextAllocator *pallocator, const GFxTextFormat *pdefTextFmt);
    void RemoveTermNull();
    bool HasTermNull() const;
    bool HasNewLine() const;
    void SetTermNullFormat();

    bool IsEmpty() const
    {
        return GetLength() == 0;
    }

    void MarkToReformat()
    {
        ++ModCounter;
    }

  public:
    struct StyledTextRun
    {
        const wchar_t *pText;
        SPInt Index;
        UPInt Length;
        GPtr<GFxTextFormat> pFormat;

        StyledTextRun() : pText(0), Index(0), Length(0)
        {
        }
        StyledTextRun(const wchar_t *textArg, SPInt indexArg, UPInt lenArg, GFxTextFormat *fmtArg)
        {
            Set(textArg, indexArg, lenArg, fmtArg);
        }

        StyledTextRun &Set(const wchar_t *textArg, SPInt indexArg, UPInt lenArg, GFxTextFormat *fmtArg)
        {
            pText = textArg;
            Index = indexArg;
            Length = lenArg;
            pFormat = fmtArg;
            return *this;
        }
    };

    class FormatRunIterator
    {
        StyledTextRun PlaceHolder;
        const TextFormatArrayType *pFormatInfo;
        TextFormatArrayType::ConstIterator FormatIterator;
        const TextBuffer *pText;

        UPInt CurTextIndex;

      public:
        FormatRunIterator(const TextFormatArrayType &fmts, const TextBuffer &textHandle);
        FormatRunIterator(const TextFormatArrayType &fmts, const TextBuffer &textHandle, UPInt index);
        FormatRunIterator(const FormatRunIterator &orig);

        FormatRunIterator &operator=(const FormatRunIterator &orig);

        inline bool IsFinished() const
        {
            return CurTextIndex >= pText->GetSize();
        }

        const StyledTextRun &operator*();
        const StyledTextRun *operator->()
        {
            return &operator*();
        }
        void operator++();
        inline void operator++(int)
        {
            operator++();
        }

        void SetTextPos(UPInt newTextPos);
    };

    struct CharacterInfo
    {
        GPtr<GFxTextFormat> pFormat;
        UPInt Index;
        wchar_t Character;

        CharacterInfo() : pFormat(NULL), Index(0), Character(0)
        {
        }
        CharacterInfo(wchar_t cArg, UPInt indexArg, GFxTextFormat *pfArg)
            : pFormat(pfArg), Index(indexArg), Character(cArg)
        {
        }
    };
    class CharactersIterator
    {
        CharacterInfo PlaceHolder;
        const TextFormatArrayType *pFormatInfo;
        TextFormatArrayType::ConstIterator FormatIterator;
        const TextBuffer *pText;

        UPInt CurTextIndex;

      public:
        CharactersIterator() : pFormatInfo(NULL), pText(NULL), CurTextIndex(0)
        {
        }
        CharactersIterator(const TextBuffer &bufArg) : pFormatInfo(NULL), pText(&bufArg), CurTextIndex(0)
        {
        }
        CharactersIterator(const GFxTextParagraph *pparagraph);
        CharactersIterator(const GFxTextParagraph *pparagraph, UPInt index);

        inline bool IsFinished() const
        {
            return pText == NULL || CurTextIndex >= pText->GetSize();
        }

        CharacterInfo &operator*();
        const CharacterInfo &operator*() const
        {
            return const_cast<CharactersIterator *>(this)->operator*();
        }
        inline CharacterInfo *operator->()
        {
            return &operator*();
        }
        inline const CharacterInfo *operator->() const
        {
            return &operator*();
        }

        void operator++();
        void operator++(int)
        {
            operator++();
        }
        void operator+=(UPInt n);

        const wchar_t *GetRemainingTextPtr(UPInt *plen) const;
        UPInt GetCurTextIndex() const
        {
            return CurTextIndex;
        }
    };
    CharactersIterator GetCharactersIterator() const
    {
        return CharactersIterator(this);
    }
    CharactersIterator GetCharactersIterator(UPInt indexArg) const
    {
        return CharactersIterator(this, indexArg);
    }

  private:
    GFxTextParagraph(const GFxTextParagraph &o);

  public:
    GFxTextParagraph(GFxTextAllocator *ptextAllocator);
    GFxTextParagraph(const GFxTextParagraph &o, GFxTextAllocator *ptextAllocator);
    GFxTextParagraph()
    {
    }
    ~GFxTextParagraph()
    {
    }

    FormatRunIterator GetIterator() const;
    FormatRunIterator GetIteratorAt(UPInt index) const;

    UPInt GetStartIndex() const
    {
        return StartIndex;
    }

    UPInt GetLength() const;

    UPInt GetSize() const
    {
        return Text.GetSize();
    }
    UPInt GetNextIndex() const
    {
        return StartIndex + GetLength();
    }

    const wchar_t *GetText() const
    {
        return Text.ToWStr();
    }
    wchar_t *GetText()
    {
        return Text.ToWStr();
    }

    wchar_t *CreatePosition(GFxTextAllocator *pallocator, UPInt pos, UPInt length = 1);
    void InsertString(GFxTextAllocator *pallocator, const wchar_t *pstr, UPInt pos, UPInt length,
                      const GFxTextFormat *pnewFmt);
    void InsertString(GFxTextAllocator *allocatorArg, const wchar_t *strArg, UPInt osArg,
                      UPInt lengthArg = GFC_MAX_UPINT)
    {
        InsertString(allocatorArg, strArg, osArg, lengthArg, NULL);
    }

    void AppendPlainText(GFxTextAllocator *pallocator, const wchar_t *pstr, UPInt length = GFC_MAX_UPINT);
    void AppendPlainText(GFxTextAllocator *pallocator, const char *putf8str, UPInt utf8StrSize = GFC_MAX_UPINT);

    void Remove(UPInt startPos, UPInt endPos = GFC_MAX_UPINT);
    void Clear();
    void FreeText(GFxTextAllocator *allocatorArg)
    {
        Text.Free(allocatorArg);
    }

    void SetText(GFxTextAllocator *pallocator, const wchar_t *pstring, UPInt length = GFC_MAX_UPINT);
    void SetTextFormat(GFxTextAllocator *pallocator, const GFxTextFormat &fmt, UPInt startPos = 0,
                       UPInt endPos = GFC_MAX_UPINT);
    GFxTextFormat GetTextFormat(UPInt startPos, UPInt endPos = GFC_MAX_UPINT) const;

    void ClearTextFormat(UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);

    void SetFormat(GFxTextAllocator *pallocator, const GFxTextParagraphFormat &fmt);
    const GFxTextParagraphFormat *GetFormat() const
    {
        return pFormat.GetPtr();
    }

    UInt32 GetId() const
    {
        return UniqueId;
    }
    UInt16 GetModCounter() const
    {
        return ModCounter;
    }

    void Copy(GFxTextAllocator *pallocator, const GFxTextParagraph &psrcPara, UPInt startSrcIndex, UPInt startDestIndex,
              UPInt length);

    void Shrink(UPInt delta);

#ifdef GFC_BUILD_DEBUG
    void CheckIntegrity() const;
#else
    void CheckIntegrity() const
    {
    }
#endif

  private:
    TextBuffer Text;
    GPtr<GFxTextParagraphFormat> pFormat;
    TextFormatArrayType FormatInfo;
    UPInt StartIndex;
    UInt32 UniqueId;
    UInt16 ModCounter;
};

class GFxStyledText : public GRefCountBase<GFxStyledText>
{
    friend class GFxTextDocView;
    friend class GFxTextCompositionString;

  public:
    class ParagraphPtrWrapper
    {
        mutable GFxTextParagraph *pPara;

      public:
        ParagraphPtrWrapper() : pPara(NULL)
        {
        }
        ParagraphPtrWrapper(GFxTextParagraph *trArg) : pPara(trArg)
        {
        }
        ParagraphPtrWrapper(const GFxTextParagraph *trArg) : pPara(const_cast<GFxTextParagraph *>(trArg))
        {
        }

        ParagraphPtrWrapper(const ParagraphPtrWrapper &trArg) : pPara(trArg.pPara)
        {
            trArg.pPara = NULL;
        }
        ~ParagraphPtrWrapper()
        {
            delete pPara;
        }

        GFxTextParagraph &operator*()
        {
            return *pPara;
        }
        const GFxTextParagraph &operator*() const
        {
            return *pPara;
        }

        GFxTextParagraph *operator->()
        {
            return pPara;
        }
        const GFxTextParagraph *operator->() const
        {
            return pPara;
        }

        GFxTextParagraph *GetPtr()
        {
            return pPara;
        }
        const GFxTextParagraph *GetPtr() const
        {
            return pPara;
        }

        operator GFxTextParagraph *()
        {
            return pPara;
        }
        operator const GFxTextParagraph *() const
        {
            return pPara;
        }

        ParagraphPtrWrapper &operator=(const GFxTextParagraph *pArg)
        {
            if (pPara != const_cast<GFxTextParagraph *>(pArg))
                delete pPara;
            pPara = const_cast<GFxTextParagraph *>(pArg);
            return *this;
        }
        ParagraphPtrWrapper &operator=(GFxTextParagraph *pArg)
        {
            if (pPara != pArg)
                delete pPara;
            pPara = pArg;
            return *this;
        }
        ParagraphPtrWrapper &operator=(const ParagraphPtrWrapper &pArg)
        {
            if (pPara != pArg.pPara)
                delete pPara;
            pPara = pArg.pPara;
            pArg.pPara = NULL;
            return *this;
        }
        bool operator==(const ParagraphPtrWrapper &pArg) const
        {
            return pPara == pArg.pPara;
        }
        bool operator==(const GFxTextParagraph *pArg) const
        {
            return pPara == pArg;
        }
    };
    struct HTMLImageTagInfo
    {
        GPtr<GFxTextImageDesc> pTextImageDesc;
        GFxString Url;
        GFxString Id;
        UInt Width, Height;
        SInt VSpace, HSpace;
        UInt ParaId;
        enum
        {
            Align_BaseLine,
            Align_Right,
            Align_Left
        };
        UByte Alignment;

        HTMLImageTagInfo() : Width(0), Height(0), VSpace(0), HSpace(0), ParaId(~0u), Alignment(Align_BaseLine)
        {
        }
    };

    typedef GTL::garray<HTMLImageTagInfo> HTMLImageTagInfoArray;
    typedef GTL::garray<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;
    typedef ParagraphArrayType::ConstIterator ParagraphsConstIterator;

    struct CharacterInfo
    {
        GPtr<GFxTextFormat> pOriginalFormat;
        GFxTextParagraph *pParagraph;
        UPInt Index;
        wchar_t Character;

        CharacterInfo() : Index(0), Character(0)
        {
        }
    };

    class CharactersIterator
    {
        ParagraphsIterator Paragraphs;
        GFxTextParagraph::CharactersIterator Characters;
        GPtr<GFxStyledText> pText;
        UPInt FirstCharInParagraphIndex;
        CharacterInfo CharInfoPlaceHolder;

      public:
        CharactersIterator(GFxStyledText *ptext);
        CharactersIterator(GFxStyledText *ptext, SInt index);
        inline bool IsFinished() const
        {
            return Characters.IsFinished() && Paragraphs.IsFinished();
        }

        CharacterInfo &operator*();
        void operator++();
        inline void operator++(int)
        {
            operator++();
        }
    };

  private:
    struct ParagraphComparator
    {
        int Compare(const GFxTextParagraph *p1Arg, UPInt indexArg) const
        {
            UPInt si1Var = p1Arg->GetStartIndex();
            if (indexArg >= si1Var && indexArg < (si1Var + p1Arg->GetSize()))
                return 0;
            return (int)(si1Var - indexArg);
        }
    };
    void EnsureTermNull();

  public:
    GFxStyledText();
    GFxStyledText(GFxTextAllocator *pallocator);
    ~GFxStyledText()
    {
        Clear();
    }

    void Clear();

    UPInt GetLength() const;

    void SetText(const char *putf8String, UPInt stringSize = GFC_MAX_UPINT);
    void SetText(const wchar_t *pstring, UPInt length = GFC_MAX_UPINT);

    GFxString GetText() const;
    void GetText(GFxWStringBuffer *pBuffer) const;
    void GetText(GFxWStringBuffer *pBuffer, UPInt startPos, UPInt endPos) const;
    void CopyStyledText(GFxStyledText *pdest, UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT) const;
    GFxStyledText *CopyStyledText(UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT) const;

    void SetHtml(const GFxString &);
    void SetHtml(const wchar_t *pstring, UPInt length = GFC_MAX_UPINT);
    GFxString GetHtml() const;

    void GetTextAndParagraphFormat(GFxTextFormat *pdestTextFmt, GFxTextParagraphFormat *pdestParaFmt, UPInt startPos,
                                   UPInt endPos = GFC_MAX_UPINT);
    bool GetTextAndParagraphFormat(const GFxTextFormat **ppdestTextFmt, const GFxTextParagraphFormat **pdestParaFmt,
                                   UPInt pos);
    void SetTextFormat(const GFxTextFormat &fmt, UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);
    void SetParagraphFormat(const GFxTextParagraphFormat &fmt, UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);

    void ClearTextFormat(UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);

    void SetDefaultTextFormat(const GFxTextFormat *pdefaultTextFmt);

    void SetDefaultTextFormat(const GFxTextFormat &defaultTextFmt);

    void SetDefaultParagraphFormat(const GFxTextParagraphFormat *pdefaultParagraphFmt);

    void SetDefaultParagraphFormat(const GFxTextParagraphFormat &defaultParagraphFmt);

    const GFxTextFormat *GetDefaultTextFormat() const
    {
        GASSERT(pDefaultTextFormat);
        return pDefaultTextFormat;
    }
    const GFxTextParagraphFormat *GetDefaultParagraphFormat() const
    {
        GASSERT(pDefaultParagraphFormat);
        return pDefaultParagraphFormat;
    }

    const GFxTextParagraph *GetParagraph(UInt aragraphIndexArg) const
    {
        return (aragraphIndexArg < GetParagraphsCount()) ? Paragraphs[aragraphIndexArg].GetPtr() : NULL;
    }
    UInt GetParagraphsCount() const
    {
        return (UInt)Paragraphs.size();
    }

    wchar_t *CreatePosition(UPInt pos, UPInt length = 1);

    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF
    };
    UPInt AppendString(const char *putf8String, UPInt stringSize = GFC_MAX_UPINT,
                       NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt AppendString(const char *putf8String, UPInt stringSize, NewLinePolicy newLinePolicy,
                       const GFxTextFormat *pdefTextFmt, const GFxTextParagraphFormat *pdefParaFmt);
    UPInt AppendString(const char *utf8StringArg, UPInt stringSizeArg, const GFxTextFormat *defTextFmtArg,
                       const GFxTextParagraphFormat *defParaFmtArg)
    {
        return AppendString(utf8StringArg, stringSizeArg, NLP_ReplaceCRLF, defTextFmtArg, defParaFmtArg);
    }
    UPInt AppendString(const wchar_t *pstr, UPInt length = ~0u, NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt AppendString(const wchar_t *pstr, UPInt length, NewLinePolicy newLinePolicy, const GFxTextFormat *pdefTextFmt,
                       const GFxTextParagraphFormat *pdefParaFmt);
    UPInt AppendString(const wchar_t *strArg, UPInt lengthArg, const GFxTextFormat *defTextFmtArg,
                       const GFxTextParagraphFormat *defParaFmtArg)
    {
        return AppendString(strArg, lengthArg, NLP_ReplaceCRLF, defTextFmtArg, defParaFmtArg);
    }

    UPInt InsertString(const wchar_t *pstr, UPInt pos, UPInt length = GFC_MAX_UPINT,
                       NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt InsertString(const wchar_t *pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy,
                       const GFxTextFormat *pdefTextFmt, const GFxTextParagraphFormat *pdefParaFmt);
    UPInt InsertString(const wchar_t *strArg, UPInt osArg, UPInt lengthArg, const GFxTextFormat *defTextFmtArg,
                       const GFxTextParagraphFormat *defParaFmtArg)
    {
        return InsertString(strArg, osArg, lengthArg, NLP_ReplaceCRLF, defTextFmtArg, defParaFmtArg);
    }

    UPInt InsertStyledText(const GFxStyledText &text, UPInt pos, UPInt length = GFC_MAX_UPINT);

    void Remove(UPInt startPos, UPInt length);

    CharactersIterator GetCharactersIterator()
    {
        return CharactersIterator(this);
    }

    void SetNewLine0D()
    {
        RTFlags |= RTFlags_NewLine0D;
    }
    void ClearNewLine0D()
    {
        RTFlags &= (~(RTFlags_NewLine0D));
    }
    bool IsNewLine0D() const
    {
        return (RTFlags & (RTFlags_NewLine0D)) != 0;
    }
    unsigned char NewLineChar() const
    {
        return IsNewLine0D() ? '\r' : '\n';
    }
    const char *NewLineStr() const
    {
        return IsNewLine0D() ? "\r" : "\n";
    }

#ifdef GFC_BUILD_DEBUG
    void CheckIntegrity() const;
#else
    void CheckIntegrity() const
    {
    }
#endif

  private:
    template <class Char>
    bool ParseHtmlImpl(const Char *phtml, UPInt htmlSize, HTMLImageTagInfoArray *pimgInfoArr = NULL,
                       bool multiline = true, bool condenseWhite = false, const GFxTextStyleManager *pstyleMgr = NULL);

  protected:
    bool ParseHtml(const char *phtml, UPInt htmlSize, HTMLImageTagInfoArray *pimgInfoArr = NULL, bool multiline = true,
                   bool condenseWhite = false, const GFxTextStyleManager *pstyleMgr = NULL);
    bool ParseHtml(const wchar_t *phtml, UPInt htmlSize, HTMLImageTagInfoArray *pimgInfoArr = NULL,
                   bool multiline = true, bool condenseWhite = false, const GFxTextStyleManager *pstyleMgr = NULL);

    void RemoveParagraph(ParagraphsIterator &paraIter, GFxTextParagraph *ppara);
    GFxTextAllocator *GetAllocator() const
    {
        if (!pTextAllocator)
            pTextAllocator = *new GFxTextAllocator();
        return pTextAllocator;
    }

    void SetMayHaveUrl()
    {
        RTFlags |= RTFlags_MayHaveUrl;
    }
    void ClearMayHaveUrl()
    {
        RTFlags &= (~(RTFlags_MayHaveUrl));
    }
    bool MayHaveUrl() const
    {
        return (RTFlags & (RTFlags_MayHaveUrl)) != 0;
    }

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt *pindexInParagraph = NULL);
    ParagraphsIterator GetParagraphByIndex(UPInt indexArg, UPInt *indexInParagraphArg = NULL) const
    {
        return const_cast<GFxStyledText *>(this)->GetParagraphByIndex(indexArg, indexInParagraphArg);
    }
    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt *pindexInParagraph = NULL);
    ParagraphsIterator GetNearestParagraphByIndex(UPInt indexArg, UPInt *indexInParagraphArg = NULL) const
    {
        return const_cast<GFxStyledText *>(this)->GetNearestParagraphByIndex(indexArg, indexInParagraphArg);
    }
    ParagraphsIterator GetParagraphIterator()
    {
        return Paragraphs.Begin();
    }
    ParagraphsIterator GetParagraphIterator() const
    {
        return const_cast<GFxStyledText *>(this)->Paragraphs.Begin();
    }

    GFxTextParagraph *AppendNewParagraph(const GFxTextParagraphFormat *pdefParaFmt = NULL);
    GFxTextParagraph *InsertNewParagraph(GFxStyledText::ParagraphsIterator &iter,
                                         const GFxTextParagraphFormat *pdefParaFmt = NULL);
    GFxTextParagraph *AppendCopyOfParagraph(const GFxTextParagraph &srcPara);
    GFxTextParagraph *InsertCopyOfParagraph(GFxStyledText::ParagraphsIterator &iter, const GFxTextParagraph &srcPara);

    GFxTextParagraph *GetLastParagraph();
    const GFxTextParagraph *GetLastParagraph() const;

    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t *ptxt);
    virtual void OnTextInserting(UPInt startPosArg, UPInt lengthArg, const char *txtArg)
    {
        GUNUSED3(startPosArg, lengthArg, txtArg);
    };
    virtual void OnTextRemoving(UPInt startPos, UPInt length);
    virtual void OnTextInserted(UPInt startPosArg, UPInt lengthArg, const wchar_t *txtArg)
    {
        GUNUSED3(startPosArg, lengthArg, txtArg);
    };
    virtual void OnParagraphRemoving(const GFxTextParagraph &para);

    virtual void OnDocumentChanged()
    {
    }

  protected:
    mutable GPtr<GFxTextAllocator> pTextAllocator;
    ParagraphArrayType Paragraphs;
    GPtr<GFxTextParagraphFormat> pDefaultParagraphFormat;
    GPtr<GFxTextFormat> pDefaultTextFormat;

    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D = 0x2
    };
    UByte RTFlags;
};

#endif
