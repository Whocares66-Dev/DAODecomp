#ifndef INC_GFXTEXTLINEBUFFER_H
#define INC_GFXTEXTLINEBUFFER_H

#include "GUTF8Util.h"
#include "GTLTypes.h"
#include "GRange.h"
#include "GRenderer.h"
#include "GFxStyles.h"
#include "GFxFontResource.h"
#include "GFxLog.h"
#include "GFxDisplayContext.h"
#include "GFxFontManager.h"
#include "GFxShape.h"
#include "GFxCharacter.h"
#include "GFxDrawingContext.h"
#include "GFxGlyphParam.h"
#include "Text/GFxTextHighlight.h"

struct GFxBatchPackage;
class GFxFontCacheManagerImpl;

#define GFX_TEXT_GUTTER 40.0f

struct GFxTextImageDesc : public GRefCountBase<GFxTextImageDesc>
{
    typedef GRenderer::Matrix MatrixType;

    GPtr<GFxShapeWithStyles> pImageShape; // 0x00928520: AddRef and the
                                          // out-of-line Release 0x00948990 on it
    GPtr<GFxCharacter> pSpriteShape;
    SInt BaseLineX, BaseLineY;
    UInt ScreenWidth, ScreenHeight;
    MatrixType Matrix;

    GFxTextImageDesc() throw();

    Float GetScreenWidth() const
    {
        return (Float)ScreenWidth;
    }
    Float GetScreenHeight() const
    {
        return (Float)ScreenHeight;
    }

    Float GetBaseLineX() const
    {
        return (Float)BaseLineX;
    }
    Float GetBaseLineY() const
    {
        return (Float)BaseLineY;
    }
};

#ifndef GFXTEXTIMAGEDESC_OUT_OF_LINE
// The game's constructor is an out-of-line function (0x00920540); users inline
// this body.
__forceinline GFxTextImageDesc::GFxTextImageDesc() throw() : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0)
{
}
#endif

struct GFxLineBufferGeometry
{
    typedef GRenderer::Matrix Matrix;

    GFxLineBufferGeometry()
        : FirstVisibleLinePos(0), VisibleRect(0, 0, 0, 0), HScrollOffset(0), SourceTextMatrix(0, 0, 0, 0, 0, 0),
          ViewportMatrix(0, 0, 0, 0, 0, 0), HeightRatio(-1), Translation(0, 0), BlurX(0), BlurY(0), SteadyCount(0),
          Flags(0)
    {
    }

    UInt FirstVisibleLinePos;
    GRectF VisibleRect;
    UInt HScrollOffset;
    Matrix SourceTextMatrix;
    Matrix ViewportMatrix;
    Float HeightRatio;
    GPointF Translation;
    Float BlurX;
    Float BlurY;
    UInt SteadyCount;
    enum
    {
        Flag_InvalidCache = 0x01,
        Flag_BatchHasUnderline = 0x02,
        Flag_StaticText = 0x04,
        Flag_Readability = 0x08,
        Flag_CheckPreciseScale = 0x10
    };
    UInt8 Flags;

    void InvalidateCache()
    {
        Flags |= Flag_InvalidCache;
    }
    void ValidateCache()
    {
        Flags &= ~Flag_InvalidCache;
    }
    bool IsCacheInvalid() const
    {
        return (Flags & Flag_InvalidCache) != 0;
    }

    void SetBatchHasUnderline()
    {
        Flags |= Flag_BatchHasUnderline;
    }
    void ClearBatchHasUnderline()
    {
        Flags &= ~Flag_BatchHasUnderline;
    }
    bool HasBatchUnderline() const
    {
        return (Flags & Flag_BatchHasUnderline) != 0;
    }

    void SetStaticText()
    {
        Flags |= Flag_StaticText;
    }
    bool IsStaticText() const
    {
        return (Flags & Flag_StaticText) != 0;
    }

    void SetReadability()
    {
        Flags |= Flag_Readability;
    }
    void ClearReadability()
    {
        Flags &= ~Flag_Readability;
    }
    bool IsReadability() const
    {
        return (Flags & Flag_Readability) != 0;
    }

    void SetCheckPreciseScale()
    {
        Flags |= Flag_CheckPreciseScale;
    }
    void ClearCheckPreciseScale()
    {
        Flags &= ~Flag_CheckPreciseScale;
    }
    bool NeedsCheckPreciseScale() const
    {
        return (Flags & Flag_CheckPreciseScale) != 0;
    }
};

class GFxTextLineBuffer
{
  public:
    typedef GRenderer::BitmapDesc BitmapDesc;
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;

    enum LineType
    {
        Line8,
        Line32
    };

    class GlyphEntry
    {

      protected:
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;

        enum
        {
            Mask_Length = 0xF,
            Shift_Length = 12,
            Mask_FontSize = 0xFFF,
            Shift_FontSize = 0,

            Flags_InBatch = 0x8000,
            Flags_NextFormat = 0x4000,
            Flags_FmtHasFont = 0x2000,
            Flags_FmtHasColor = 0x1000,
            Flags_FmtHasImage = 0x0800,

            Flags_Underline = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar = 0x0100,
            Flags_Url = 0x0080,
            Flags_NegAdvance = 0x0040,
            Flags_ShadowInBatch = 0x0020,
            Flags_FractionalFontSize = 0x0010,
            Flags_WordWrapSeparator = 0x0008,
            Flags_ComposStrGlyph = 0x0004
        };
        UInt16 Flags;

        void SetNegAdvance()
        {
            Flags |= Flags_NegAdvance;
        }
        void ClearNegAdvance()
        {
            Flags &= ~Flags_NegAdvance;
        }
        bool IsNegAdvance() const
        {
            return (Flags & Flags_NegAdvance) != 0;
        }

      public:
        GlyphEntry()
        {
            Init();
        }

        void Init()
        {
            Flags = 0;
        }
        void SetIndex(UInt indexArg)
        {
            GASSERT(indexArg < 65536 || indexArg == ~0u);
            Index = (UInt16)indexArg;
        }
        UInt GetIndex() const
        {
            return (Index < 65535) ? Index : ~0u;
        }

        UInt GetLength() const
        {
            return (LenAndFontSize >> Shift_Length) & Mask_Length;
        }
        void SetLength(UInt lenArg)
        {
            GASSERT(lenArg <= Mask_Length);
            LenAndFontSize = (UInt16)((LenAndFontSize & (~(Mask_Length << Shift_Length))) |
                                      ((lenArg & Mask_Length) << Shift_Length));
        }

        void SetFontSize(UInt fsArg)
        {
            GASSERT(fsArg <= Mask_FontSize);
            LenAndFontSize = (UInt16)((LenAndFontSize & (~(Mask_FontSize << Shift_FontSize))) |
                                      ((fsArg & Mask_FontSize) << Shift_FontSize));
        }
        void SetFontSize(Float fsArg)
        {
            if (fsArg < 256.f)
            {
                UInt fxpSizeVar = (UInt)(fsArg * 16.f);
                if (fxpSizeVar & 0xF)
                {
                    Flags |= Flags_FractionalFontSize;
                    SetFontSize((UInt)fxpSizeVar);
                    return;
                }
            }
            Flags &= ~Flags_FractionalFontSize;
            SetFontSize((UInt)fsArg);
        }
        void SetFontSizeInTwips(UInt fsArg)
        {
            if (fsArg < PixelsToTwips(256u))
            {
                UInt fxpSizeVar = (fsArg << 4) / 20;
                if (fxpSizeVar & 0xF)
                {
                    Flags |= Flags_FractionalFontSize;
                    SetFontSize((UInt)fxpSizeVar);
                    return;
                }
            }
            Flags &= ~Flags_FractionalFontSize;
            SetFontSize((UInt)fsArg);
        }
        Float GetFontSize() const
        {
            UInt fszVar = (LenAndFontSize >> Shift_FontSize) & Mask_FontSize;
            if (!(Flags & Flags_FractionalFontSize))
                return Float(fszVar);
            return Float(fszVar) / 16.f;
        }

        void SetInBatch()
        {
            Flags |= Flags_InBatch;
        }
        void ClearInBatch()
        {
            Flags &= ~Flags_InBatch;
        }
        bool IsInBatch() const
        {
            return (Flags & Flags_InBatch) != 0;
        }

        void SetShadowInBatch()
        {
            Flags |= Flags_ShadowInBatch;
        }
        void ClearShadowInBatch()
        {
            Flags &= ~Flags_ShadowInBatch;
        }
        bool IsShadowInBatch() const
        {
            return (Flags & Flags_ShadowInBatch) != 0;
        }

        void SetComposStrGlyph()
        {
            Flags |= Flags_ComposStrGlyph;
        }
        void ClearComposStrGlyph()
        {
            Flags &= ~Flags_ComposStrGlyph;
        }
        bool IsComposStrGlyph() const
        {
            return (Flags & Flags_ComposStrGlyph) != 0;
        }

        void SetNextFormat()
        {
            Flags |= Flags_NextFormat;
        }
        void ClearNextFormat()
        {
            Flags &= ~Flags_NextFormat;
        }
        bool IsNextFormat() const
        {
            return (Flags & Flags_NextFormat) != 0;
        }

        void SetFmtHasFont()
        {
            Flags |= Flags_FmtHasFont;
        }
        void ClearFmtHasFont()
        {
            Flags &= ~Flags_FmtHasFont;
        }
        bool IsFmtHasFont() const
        {
            return (Flags & Flags_FmtHasFont) != 0;
        }

        void SetFmtHasColor()
        {
            Flags |= Flags_FmtHasColor;
        }
        void ClearFmtHasColor()
        {
            Flags &= ~Flags_FmtHasColor;
        }
        bool IsFmtHasColor() const
        {
            return (Flags & Flags_FmtHasColor) != 0;
        }

        void SetFmtHasImage()
        {
            Flags |= Flags_FmtHasImage;
        }
        void ClearFmtHasImage()
        {
            Flags &= ~Flags_FmtHasImage;
        }
        bool IsFmtHasImage() const
        {
            return (Flags & Flags_FmtHasImage) != 0;
        }

        void SetUnderline()
        {
            Flags |= Flags_Underline;
        }
        void ClearUnderline()
        {
            Flags &= ~Flags_Underline;
        }
        bool IsUnderline() const
        {
            return (Flags & Flags_Underline) != 0;
        }

        void SetInvisibleChar()
        {
            Flags |= Flags_InvisibleChar;
        }
        void ClearInvisibleChar()
        {
            Flags &= ~Flags_InvisibleChar;
        }
        bool IsCharInvisible() const
        {
            return (Flags & Flags_InvisibleChar) != 0;
        }

        void SetNewLineChar()
        {
            Flags |= Flags_NewLineChar;
        }
        void ClearNewLineChar()
        {
            Flags &= ~Flags_NewLineChar;
        }
        bool IsNewLineChar() const
        {
            return (Flags & Flags_NewLineChar) != 0;
        }
        bool IsEOFChar() const
        {
            return IsNewLineChar() && GetLength() == 0;
        }

        void SetUrl()
        {
            Flags |= Flags_Url;
        }
        void ClearUrl()
        {
            Flags &= ~Flags_Url;
        }
        bool IsUrl() const
        {
            return (Flags & Flags_Url) != 0;
        }

        void SetWordWrapSeparator()
        {
            Flags |= Flags_WordWrapSeparator;
        }
        void ClearWordWrapSeparator()
        {
            Flags &= ~Flags_WordWrapSeparator;
        }
        bool IsWordWrapSeparator() const
        {
            return (Flags & Flags_WordWrapSeparator) != 0;
        }

        void SetAdvance(SInt vArg)
        {
            GASSERT(vArg >= -65536 && vArg < 65536);
            if (vArg >= 0)
            {
                Advance = (UInt16)vArg;
                ClearNegAdvance();
            }
            else
            {
                Advance = (UInt16)GTL::gabs(vArg);
                SetNegAdvance();
            }
        }

        SInt GetAdvance() const
        {
            return (!IsNegAdvance()) ? Advance : -(SInt)(Advance);
        }

        void ClearFlags()
        {
            Flags = 0;
        }
    };

    union GFxFormatDataEntry {
        GFxFontHandle *pFont;
        GFxTextImageDesc *pImage;
        UInt32 Color;
    };

    class GlyphIterator
    {
        GlyphEntry *pGlyphs;
        GlyphEntry *pEndGlyphs;
        GFxFormatDataEntry *pNextFormatData;
        GFxTextHighlighterPosIterator HighlighterIter;
        UInt32 Color, OrigColor, UnderlineColor;
        GPtr<GFxFontHandle> pFontHandle;
        GPtr<GFxTextImageDesc> pImage;

        GFxTextHighlightInfo::UnderlineStyle UnderlineStyle;
        UInt Delta;

        void UpdateDesc();

      public:
        GlyphIterator(void *glyphsArg, UInt glyphsCountArg, GFxFormatDataEntry *fmtDataArg)
            : Color(0), OrigColor(0), UnderlineColor(0), UnderlineStyle(GFxTextHighlightInfo::Underline_None), Delta(0)
        {
            pGlyphs = reinterpret_cast<GlyphEntry *>(glyphsArg);
            pEndGlyphs = pGlyphs + glyphsCountArg;
            pNextFormatData = fmtDataArg;
            UpdateDesc();
        }
        GlyphIterator(void *glyphsArg, UInt glyphsCountArg, GFxFormatDataEntry *fmtDataArg,
                      const GFxTextHighlighter &highlighterArg, UPInt lineStartPosArg)
            : Color(0), OrigColor(0), UnderlineColor(0), UnderlineStyle(GFxTextHighlightInfo::Underline_None), Delta(0)
        {
            HighlighterIter = highlighterArg.GetPosIterator(lineStartPosArg);
            pGlyphs = reinterpret_cast<GlyphEntry *>(glyphsArg);
            pEndGlyphs = pGlyphs + glyphsCountArg;
            pNextFormatData = fmtDataArg;
            UpdateDesc();
        }

        bool IsFinished() const
        {
            return !pGlyphs || pGlyphs >= pEndGlyphs;
        }
        void operator++()
        {
            if (!IsFinished())
            {
                if (Delta == 0)
                    Delta = pGlyphs->GetLength();
                ++pGlyphs;
                if (pGlyphs->GetLength() > 0 && Delta > 0)
                {
                    if (!HighlighterIter.IsFinished())
                    {
                        HighlighterIter += Delta;
                        Delta = 0;
                    }
                }
                UpdateDesc();
            }
        }
        GFxFontResource *GetFont() const
        {
            return (pFontHandle) ? pFontHandle->GetFont() : NULL;
        }
        bool IsFauxBold() const
        {
            return (pFontHandle) ? pFontHandle->IsFauxBold() : false;
        }
        bool IsFauxItalic() const
        {
            return (pFontHandle) ? pFontHandle->IsFauxItalic() : false;
        }
        bool IsFauxBoldItalic() const
        {
            return (pFontHandle) ? pFontHandle->IsFauxBoldItalic() : false;
        }
        UInt GetFauxFontStyle()
        {
            return (pFontHandle) ? pFontHandle->GetFauxFontStyle() : 0;
        }
        GColor GetColor() const
        {
            return GColor(Color);
        }
        GlyphEntry &GetGlyph() const
        {
            return *pGlyphs;
        }
        GFxTextImageDesc *GetImage() const
        {
            return pImage;
        }
        bool HasImage() const
        {
            return !!pImage;
        }
        bool IsUnderline() const
        {
            return UnderlineStyle != GFxTextHighlightInfo::Underline_None;
        }
        bool IsSingleUnderline() const
        {
            return (UnderlineStyle == GFxTextHighlightInfo::Underline_Single);
        }
        bool IsThickUnderline() const
        {
            return (UnderlineStyle == GFxTextHighlightInfo::Underline_Thick);
        }
        bool IsDottedUnderline() const
        {
            return (UnderlineStyle == GFxTextHighlightInfo::Underline_Dotted);
        }
        bool IsDitheredSingleUnderline() const
        {
            return (UnderlineStyle == GFxTextHighlightInfo::Underline_DitheredSingle);
        }
        bool IsDitheredThickUnderline() const
        {
            return (UnderlineStyle == GFxTextHighlightInfo::Underline_DitheredThick);
        }
        GColor GetUnderlineColor() const
        {
            return GColor(UnderlineColor);
        }
        GFxTextHighlightInfo::UnderlineStyle GetUnderlineStyle() const
        {
            return UnderlineStyle;
        }
    };
    class GlyphInserter
    {
        GlyphEntry *pGlyphs;
        GFxFormatDataEntry *pNextFormatData;
        UInt GlyphIndex;
        UInt GlyphsCount;
        UInt FormatDataIndex;

      public:
        GlyphInserter() : pGlyphs(NULL), pNextFormatData(NULL), GlyphIndex(0), GlyphsCount(0), FormatDataIndex(0)
        {
        }
        GlyphInserter(GlyphEntry *glyphsArg, UInt glyphsCountArg, GFxFormatDataEntry *fmtDataArg)
            : pGlyphs(reinterpret_cast<GlyphEntry *>(glyphsArg)), pNextFormatData(fmtDataArg), GlyphIndex(0),
              GlyphsCount(glyphsCountArg), FormatDataIndex(0)
        {
        }
        GlyphInserter(const GlyphInserter &giArg)
        {
            operator=(giArg);
        }
        GlyphInserter &operator=(const GlyphInserter &giArg)
        {
            pGlyphs = giArg.pGlyphs;
            pNextFormatData = giArg.pNextFormatData;
            GlyphIndex = giArg.GlyphIndex;
            GlyphsCount = giArg.GlyphsCount;
            FormatDataIndex = giArg.FormatDataIndex;
            return *this;
        }
        void Reset()
        {
            GlyphIndex = FormatDataIndex = 0;
        }
        bool IsFinished() const
        {
            return !pGlyphs || GlyphIndex >= GlyphsCount;
        }
        void operator++()
        {
            if (!IsFinished())
            {
                ++GlyphIndex;
            }
        }
        void operator++(int)
        {
            if (!IsFinished())
            {
                ++GlyphIndex;
            }
        }
        GlyphEntry &GetGlyph()
        {
            GlyphEntry &pgVar = pGlyphs[GlyphIndex];
            pgVar.Init();
            return pgVar;
        }
        void AddFont(GFxFontHandle *fontArg)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasFont());
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasColor());
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasImage());
            pGlyphs[GlyphIndex].SetFmtHasFont();
            pNextFormatData[FormatDataIndex++].pFont = fontArg;
            fontArg->AddRef();
        }
        void AddColor(GColor colorArg)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasColor());
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasImage());
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex++].Color = colorArg.ToColor32();
        }
        void AddImage(GFxTextImageDesc *imageArg)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasFont());
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasColor());
            GASSERT(!pGlyphs[GlyphIndex].IsFmtHasImage());
            pGlyphs[GlyphIndex].SetFmtHasImage();
            pNextFormatData[FormatDataIndex++].pImage = imageArg;
            imageArg->AddRef();
        }
        UInt GetFormatDataElementsCount() const
        {
            return FormatDataIndex;
        }
        UInt GetGlyphIndex() const
        {
            return GlyphIndex;
        }

        void ResetTo(const GlyphInserter &savedPos);

        GlyphEntry *GetReadyGlyphs(UInt *numGlyphsArg)
        {
            *numGlyphsArg = GetGlyphIndex();
            return pGlyphs;
        }
    };
    struct LineData32
    {
        UInt32 GlyphsCount;
        UInt32 TextPos;
        SInt32 OffsetX, OffsetY;
        UInt32 Width, Height;
        UInt32 ParagraphId;
        UInt32 TextLength;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        SInt16 Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPos = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
            TextLength = 0;
        }
        static UInt GetLineStructSize()
        {
            struct _a
            {
                UInt32 b;
                UInt16 a;
            };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }

        UInt GetTextPos() const
        {
            return TextPos;
        }
        void SetTextPos(UInt tpArg)
        {
            TextPos = tpArg;
        }

        UInt GetNumGlyphs() const
        {
            return GlyphsCount;
        }
        void SetNumGlyphs(UInt tpArg)
        {
            GlyphsCount = tpArg;
        }

        GlyphEntry *GetGlyphs() const
        {
            return reinterpret_cast<GlyphEntry *>(((UByte *)this) + GetLineStructSize());
        }

        void SetTextLength(UInt lenArg)
        {
            TextLength = (UInt32)lenArg;
        }
        UInt GetTextLength() const
        {
            return TextLength;
        }

        void SetBaseLineOffset(Float baseLineArg)
        {
            BaseLineOffset = (UInt16)baseLineArg;
        }
        Float GetBaseLineOffset() const
        {
            return Float(BaseLineOffset);
        }

        void SetLeading(SInt leadingArg)
        {
            GASSERT(leadingArg >= -32768 && leadingArg < 32768);
            Leading = (SInt16)leadingArg;
        }
        SInt GetLeading() const
        {
            return SInt(Leading);
        }
        SInt GetNonNegLeading() const
        {
            return Leading > 0 ? SInt(Leading) : 0;
        }

        void SetBounds(const GRectF &boundsArg)
        {
            SetOffset(boundsArg.TopLeft());
            SetDimensions((SInt)boundsArg.Width(), (SInt)boundsArg.Height());
        }

        void SetDimensions(SInt wArg, SInt hArg)
        {
            GASSERT(wArg >= 0 && hArg >= 0 && wArg < INT_MAX && hArg < INT_MAX);
            Width = UInt32(wArg);
            Height = UInt32(hArg);
        }
        SInt GetWidth() const
        {
            return SInt(Width);
        }
        SInt GetHeight() const
        {
            return SInt(Height);
        }

        void SetOffset(const GPointF &pArg)
        {
            OffsetX = SInt(pArg.x);
            OffsetY = SInt(pArg.y);
        }
        GPointF GetOffset() const
        {
            return GPointF(Float(OffsetX), Float(OffsetY));
        }
        Float GetOffsetX() const
        {
            return Float(OffsetX);
        }
        Float GetOffsetY() const
        {
            return Float(OffsetY);
        }
        void SetOffsetX(Float xArg)
        {
            OffsetX = (SInt32)xArg;
        }
        void SetOffsetY(Float yArg)
        {
            OffsetY = (SInt32)yArg;
        }

        UInt GetParagraphId() const
        {
            return ParagraphId;
        }
        void SetParagraphId(UInt idArg)
        {
            ParagraphId = idArg;
        }
        UInt16 GetParagraphModId() const
        {
            return ParagraphModId;
        }
        void SetParagraphModId(UInt16 idArg)
        {
            ParagraphModId = idArg;
        }
    };

    struct LineData8
    {
        UInt32 ParagraphId;
        UInt32 TextPosAndLength;
        SInt32 OffsetX, OffsetY;
        UInt16 Width, Height;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        UInt8 GlyphsCount;
        SInt8 Leading;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,

            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };

        void Init()
        {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
        static UInt GetLineStructSize()
        {
            struct _a
            {
                UInt32 b;
                UInt16 a;
            };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }

        UInt GetTextPos() const
        {
            UInt vVar = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (vVar == Mask_TextPos) ? ~0u : vVar;
        }
        void SetTextPos(UInt tpArg)
        {
            GASSERT(tpArg <= Mask_TextPos || tpArg == ~0u);
            TextPosAndLength =
                (TextPosAndLength & (~(Mask_TextPos << Shift_TextPos))) | ((tpArg & Mask_TextPos) << Shift_TextPos);
        }

        UInt GetNumGlyphs() const
        {
            return GlyphsCount;
        }
        void SetNumGlyphs(UInt tpArg)
        {
            GASSERT(tpArg < 256);
            GlyphsCount = (UInt8)tpArg;
        }

        GlyphEntry *GetGlyphs() const
        {
            return reinterpret_cast<GlyphEntry *>(((UByte *)this) + GetLineStructSize());
        }

        void SetTextLength(UInt lenArg)
        {
            GASSERT(lenArg < 256);
            TextPosAndLength = (TextPosAndLength & (~(Mask_TextLength << Shift_TextLength))) |
                               ((lenArg & Mask_TextLength) << Shift_TextLength);
        }
        UInt GetTextLength() const
        {
            return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength;
        }

        void SetBaseLineOffset(Float baseLineArg)
        {
            BaseLineOffset = (UInt16)baseLineArg;
        }
        Float GetBaseLineOffset() const
        {
            return Float(BaseLineOffset);
        }

        void SetLeading(SInt leadingArg)
        {
            GASSERT(leadingArg >= -128 && leadingArg < 128);
            Leading = (SInt8)leadingArg;
        }
        SInt GetLeading() const
        {
            return SInt(Leading);
        }
        SInt GetNonNegLeading() const
        {
            return Leading > 0 ? SInt(Leading) : 0;
        }

        void SetBounds(const GRectF &boundsArg)
        {
            SetOffset(boundsArg.TopLeft());
            SetDimensions((SInt)boundsArg.Width(), (SInt)boundsArg.Height());
        }

        void SetDimensions(SInt wArg, SInt hArg)
        {
            GASSERT(wArg >= 0 && hArg >= 0 && wArg < 65536 && hArg < 65536);
            Width = UInt16(wArg);
            Height = UInt16(hArg);
        }
        SInt GetWidth() const
        {
            return SInt(Width);
        }
        SInt GetHeight() const
        {
            return SInt(Height);
        }

        void SetOffset(const GPointF &pArg)
        {
            OffsetX = SInt32(pArg.x);
            OffsetY = SInt32(pArg.y);
        }
        GPointF GetOffset() const
        {
            return GPointF(Float(OffsetX), Float(OffsetY));
        }
        Float GetOffsetX() const
        {
            return Float(OffsetX);
        }
        Float GetOffsetY() const
        {
            return Float(OffsetY);
        }
        void SetOffsetX(Float xArg)
        {
            OffsetX = (SInt32)xArg;
        }
        void SetOffsetY(Float yArg)
        {
            OffsetY = (SInt32)yArg;
        }

        UInt GetParagraphId() const
        {
            return ParagraphId;
        }
        void SetParagraphId(UInt idArg)
        {
            ParagraphId = idArg;
        }
        UInt16 GetParagraphModId() const
        {
            return ParagraphModId;
        }
        void SetParagraphModId(UInt16 idArg)
        {
            ParagraphModId = idArg;
        }
    };

    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8 = 0x80000000u,
            Flags_Initialized = 0x40000000u,

            Mask_MemSize = 0x0FFFFFFFu,
            Shift_MemSize = 0,

            Mask_Alignment = 0x3,
            Shift_Alignment = 28
        };
        union {
            LineData32 Data32;
            LineData8 Data8;
        };

      public:
        enum Alignment
        {
            Align_Left = 0,
            Align_Right = 1,
            Align_Center = 2
        };

      public:
        Line() : MemSize(0)
        {
        }

        void InitLine8()
        {
            MemSize &= Mask_MemSize;
            MemSize |= Flags_Data8;
            MemSize |= Flags_Initialized;
            Data8.Init();
        }
        void InitLine32()
        {
            MemSize &= Mask_MemSize;
            MemSize |= Flags_Initialized;
            Data32.Init();
        }
        void ClearInitialized()
        {
            MemSize &= ~Flags_Initialized;
        }
        bool IsInitialized() const
        {
            return (MemSize & Flags_Initialized) != 0;
        }
        static UInt GetLineStructSize(LineType lineTypeArg)
        {
            return sizeof(UInt32) + (lineTypeArg == Line8) ? LineData8::GetLineStructSize()
                                                           : LineData32::GetLineStructSize();
        }
        void Release();

        inline bool IsData8() const
        {
            return (MemSize & Flags_Data8) != 0;
        }
        inline bool IsData32() const
        {
            return !IsData8();
        }

        void SetMemSize(UInt lenArg)
        {
            GASSERT(lenArg <= Mask_MemSize);
            MemSize = (MemSize & (~(Mask_MemSize << Shift_MemSize))) | ((lenArg & Mask_MemSize) << Shift_MemSize);
        }
        UInt GetMemSize() const
        {
            return (MemSize >> Shift_MemSize) & Mask_MemSize;
        }

        void SetAlignment(Alignment aArg)
        {
            MemSize = (MemSize & (~(Mask_Alignment << Shift_Alignment))) | ((aArg & Mask_Alignment) << Shift_Alignment);
        }
        Alignment GetAlignment() const
        {
            return (Alignment)((MemSize >> Shift_Alignment) & Mask_Alignment);
        }
        bool IsLeftAlignment() const
        {
            return (GetAlignment() == Align_Left);
        }
        bool IsRightAlignment() const
        {
            return (GetAlignment() == Align_Right);
        }
        bool IsCenterAlignment() const
        {
            return (GetAlignment() == Align_Center);
        }

        UInt GetTextPos() const
        {
            return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos();
        }
        void SetTextPos(UInt tpArg)
        {
            (IsData8()) ? Data8.SetTextPos(tpArg) : Data32.SetTextPos(tpArg);
        }

        UInt GetNumGlyphs() const
        {
            return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs();
        }
        void SetNumGlyphs(UInt tpArg)
        {
            (IsData8()) ? Data8.SetNumGlyphs(tpArg) : Data32.SetNumGlyphs(tpArg);
        }

        GlyphEntry *GetGlyphs() const
        {
            return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs();
        }
        GFxFormatDataEntry *GetFormatData() const;

        void SetTextLength(UInt lenArg)
        {
            (IsData8()) ? Data8.SetTextLength(lenArg) : Data32.SetTextLength(lenArg);
        }
        UInt GetTextLength() const
        {
            return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength();
        }

        void SetBaseLineOffset(Float baseLineArg)
        {
            (IsData8()) ? Data8.SetBaseLineOffset(baseLineArg) : Data32.SetBaseLineOffset(baseLineArg);
        }
        Float GetBaseLineOffset() const
        {
            return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset();
        }

        Float GetAscent() const
        {
            return GetBaseLineOffset();
        }
        Float GetDescent() const
        {
            return GetHeight() - GetBaseLineOffset();
        }

        void SetLeading(SInt leadingArg)
        {
            (IsData8()) ? Data8.SetLeading(leadingArg) : Data32.SetLeading(leadingArg);
        }
        SInt GetLeading() const
        {
            return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading();
        }
        SInt GetNonNegLeading() const
        {
            return (IsData8()) ? Data8.GetNonNegLeading() : Data32.GetNonNegLeading();
        }

        void SetBounds(const GRectF &boundsArg)
        {
            (IsData8()) ? Data8.SetBounds(boundsArg) : Data32.SetBounds(boundsArg);
        }
        void SetDimensions(SInt wArg, SInt hArg)
        {
            (IsData8()) ? Data8.SetDimensions(wArg, hArg) : Data32.SetDimensions(wArg, hArg);
        }
        SInt GetWidth() const
        {
            return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth();
        }
        SInt GetHeight() const
        {
            return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight();
        }

        void SetOffset(const GPointF &pArg)
        {
            (IsData8()) ? Data8.SetOffset(pArg) : Data32.SetOffset(pArg);
        }
        GPointF GetOffset() const
        {
            return (IsData8()) ? Data8.GetOffset() : Data32.GetOffset();
        }
        Float GetOffsetX() const
        {
            return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX();
        }
        Float GetOffsetY() const
        {
            return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY();
        }
        void SetOffsetX(Float xArg)
        {
            (IsData8()) ? Data8.SetOffsetX(xArg) : Data32.SetOffsetX(xArg);
        }
        void SetOffsetY(Float yArg)
        {
            (IsData8()) ? Data8.SetOffsetY(yArg) : Data32.SetOffsetY(yArg);
        }

        UInt GetParagraphId() const
        {
            return (IsData8()) ? Data8.GetParagraphId() : Data32.GetParagraphId();
        }
        UInt16 GetParagraphModId() const
        {
            return (IsData8()) ? Data8.GetParagraphModId() : Data32.GetParagraphModId();
        }
        void SetParagraphId(UInt idArg)
        {
            (IsData8()) ? Data8.SetParagraphId(idArg) : Data32.SetParagraphId(idArg);
        }
        void SetParagraphModId(UInt16 idArg)
        {
            (IsData8()) ? Data8.SetParagraphModId(idArg) : Data32.SetParagraphModId(idArg);
        }

        GlyphIterator Begin()
        {
            return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData());
        }
        GlyphIterator Begin(const GFxTextHighlighter *highlighterArg)
        {
            if (highlighterArg)
                return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData(), *highlighterArg, GetTextPos());
            else
                return Begin();
        }

        bool HasNewLine() const;
    };

  private:
    struct LineIndexComparator
    {
        int Compare(const Line *p1Arg, int indexArg) const
        {
            GASSERT(p1Arg);
            int si1Var = p1Arg->GetTextPos();
            if (indexArg >= si1Var && indexArg < (int)(si1Var + p1Arg->GetTextLength()))
                return 0;
            return si1Var - indexArg;
        }
    };

    struct LineYOffsetComparator
    {
        int Compare(const Line *p1Arg, Float yoffsetArg) const
        {
            GASSERT(p1Arg);
            Float si1Var = p1Arg->GetOffsetY();
            if (yoffsetArg >= si1Var && yoffsetArg < si1Var + p1Arg->GetHeight() + p1Arg->GetLeading())
                return 0;
            return int(si1Var - yoffsetArg);
        }
    };

    static void ReleasePartOfLine(GlyphEntry *pglyphs, UInt n, GFxFormatDataEntry *pnextFormatData);

  public:
    GFxTextLineBuffer();
    ~GFxTextLineBuffer();

    Line &operator[](UInt osArg)
    {
        return *Lines[osArg];
    }
    const Line &operator[](UInt osArg) const
    {
        return *Lines[osArg];
    }
    UInt size() const
    {
        return (UInt)Lines.size();
    }

    void ResetCache();

    void ClearLines()
    {
        InvalidateCache();
        RemoveLines(0, (UInt)Lines.size());
    }

    friend class Iterator;
    friend class ConstIterator;

    class ConstIterator
    {
        friend class GFxTextLineBuffer;

        const GFxTextLineBuffer *pLineBuffer;
        const GFxTextHighlighter *pHighlight;
        UInt CurrentPos;
        Float YOffset;
        bool StaticText;

        ConstIterator(const GFxTextLineBuffer &lbArg)
            : pLineBuffer(&lbArg), CurrentPos(0), YOffset(0), StaticText(lbArg.IsStaticText())
        {
        }

      public:
        ConstIterator() : pLineBuffer(NULL), CurrentPos(0), YOffset(0), StaticText(0)
        {
        }
        ConstIterator(const ConstIterator &itArg)
            : pLineBuffer(itArg.pLineBuffer), CurrentPos(itArg.CurrentPos), YOffset(itArg.YOffset),
              StaticText(itArg.StaticText)
        {
        }
        ConstIterator(const GFxTextLineBuffer &lbArg, UInt osArg, Float yoffsetArg = 0)
            : pLineBuffer(&lbArg), CurrentPos(osArg), YOffset(yoffsetArg), StaticText(lbArg.IsStaticText())
        {
        }

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.size() || (SInt)CurrentPos < 0;
        }
        bool IsVisible() const
        {
            if (!IsFinished())
            {
                if (StaticText)
                    return true;

                return pLineBuffer->IsLineVisible(CurrentPos, YOffset);
            }
            return false;
        }

        ConstIterator &operator++()
        {
            GASSERT(pLineBuffer);
            if (CurrentPos < pLineBuffer->Lines.size())
                ++CurrentPos;
            return *this;
        }
        ConstIterator operator++(int)
        {
            GASSERT(pLineBuffer);
            ConstIterator itVar(*this);
            if (CurrentPos < pLineBuffer->Lines.size())
                ++CurrentPos;
            return itVar;
        }
        ConstIterator &operator--()
        {
            GASSERT(pLineBuffer);
            if ((SInt)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        ConstIterator operator--(int)
        {
            GASSERT(pLineBuffer);
            ConstIterator itVar(*this);
            if ((SInt)CurrentPos >= 0)
                --CurrentPos;
            return itVar;
        }
        ConstIterator operator+(UInt deltaArg) const
        {
            return ConstIterator(*pLineBuffer, CurrentPos + deltaArg, YOffset);
        }
        ConstIterator operator-(UInt deltaArg) const
        {
            return ConstIterator(*pLineBuffer, CurrentPos - deltaArg, YOffset);
        }
        const Line &operator*() const
        {
            GASSERT(pLineBuffer);
            return (*pLineBuffer)[CurrentPos];
        }
        const Line *operator->() const
        {
            GASSERT(pLineBuffer);
            return &(*pLineBuffer)[CurrentPos];
        }
        const Line *GetPtr() const
        {
            GASSERT(pLineBuffer);
            return &(*pLineBuffer)[CurrentPos];
        }
        UInt GetIndex() const
        {
            return ((SInt)CurrentPos >= 0) ? UInt(CurrentPos) : ~0u;
        }

        void SetHighlighter(const GFxTextHighlighter *phArg)
        {
            pHighlight = phArg;
        }
        const GFxTextHighlighter *GetGighlighter() const
        {
            return pHighlight;
        }
    };

    class Iterator
    {
        friend class GFxTextLineBuffer;

        GFxTextLineBuffer *pLineBuffer;
        const GFxTextHighlighter *pHighlight;
        UInt CurrentPos;
        Float YOffset;
        bool StaticText;

        Iterator(GFxTextLineBuffer &lbArg)
            : pLineBuffer(&lbArg), pHighlight(NULL), CurrentPos(0), YOffset(0), StaticText(lbArg.IsStaticText())
        {
        }
        Iterator(GFxTextLineBuffer &lbArg, UInt osArg, Float yoffsetArg = 0)
            : pLineBuffer(&lbArg), pHighlight(NULL), CurrentPos(osArg), YOffset(yoffsetArg),
              StaticText(lbArg.IsStaticText())
        {
        }

      public:
        Iterator() : pLineBuffer(NULL), pHighlight(NULL), CurrentPos(0), YOffset(0), StaticText(false)
        {
        }
        Iterator(const Iterator &itArg)
            : pLineBuffer(itArg.pLineBuffer), pHighlight(itArg.pHighlight), CurrentPos(itArg.CurrentPos),
              YOffset(itArg.YOffset), StaticText(itArg.StaticText)
        {
        }

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.size() || (SInt)CurrentPos < 0;
        }
        bool IsVisible() const
        {
            if (!IsFinished())
            {
                if (StaticText)
                    return true;

                return pLineBuffer->IsLineVisible(CurrentPos, YOffset);
            }
            return false;
        }

        Iterator &operator++()
        {
            GASSERT(pLineBuffer);
            if (CurrentPos < pLineBuffer->Lines.size())
                ++CurrentPos;
            return *this;
        }
        Iterator operator++(int)
        {
            GASSERT(pLineBuffer);
            Iterator itVar(*this);
            if (CurrentPos < pLineBuffer->Lines.size())
                ++CurrentPos;
            return itVar;
        }
        Iterator &operator--()
        {
            GASSERT(pLineBuffer);
            if ((SInt)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        Iterator operator--(int)
        {
            GASSERT(pLineBuffer);
            Iterator itVar(*this);
            if ((SInt)CurrentPos >= 0)
                --CurrentPos;
            return itVar;
        }
        Line &operator*() const
        {
            GASSERT(pLineBuffer);
            return (*pLineBuffer)[CurrentPos];
        }
        Line *operator->() const
        {
            GASSERT(pLineBuffer);
            return &(*pLineBuffer)[CurrentPos];
        }
        Line *GetPtr() const
        {
            GASSERT(pLineBuffer);
            return &(*pLineBuffer)[CurrentPos];
        }
        void Remove(UInt numArg = 1)
        {
            if (!IsFinished())
            {
                pLineBuffer->RemoveLines(CurrentPos, numArg);
            }
        }
        Iterator operator+(UInt deltaArg) const
        {
            return Iterator(*pLineBuffer, CurrentPos + deltaArg, YOffset);
        }
        Iterator operator-(UInt deltaArg) const
        {
            return Iterator(*pLineBuffer, CurrentPos - deltaArg, YOffset);
        }
        Line *InsertNewLine(UInt glyphCountArg, UInt formatDataElementsCountArg, LineType lineTypeArg)
        {
            GASSERT(pLineBuffer);
            UInt osVar = GetIndex();
            if (osVar == ~0u)
                osVar = (UInt)pLineBuffer->Lines.size();
            Line *lineVar = pLineBuffer->InsertNewLine(osVar, glyphCountArg, formatDataElementsCountArg, lineTypeArg);
            ++CurrentPos;
            return lineVar;
        }
        UInt GetIndex() const
        {
            return ((SInt)CurrentPos >= 0) ? UInt(CurrentPos) : ~0u;
        }

        void SetHighlighter(const GFxTextHighlighter *phArg)
        {
            pHighlight = phArg;
        }
        const GFxTextHighlighter *GetHighlighter() const
        {
            return pHighlight;
        }

        GFxTextLineBuffer::ConstIterator GetConstIterator() const;
    };

    Iterator Begin()
    {
        return Iterator(*this);
    }
    Iterator BeginVisible(Float yoffsetArg)
    {
        return Iterator(*this, Geom.FirstVisibleLinePos, yoffsetArg);
    }
    Iterator Last()
    {
        return Iterator(*this, (UInt)Lines.size() - 1);
    }
    Iterator FindLineByTextPos(UPInt textPos);
    Iterator FindLineAtYOffset(Float yoff);

    ConstIterator Begin() const
    {
        return ConstIterator(*this);
    }
    ConstIterator BeginVisible(Float yoffsetArg) const
    {
        return ConstIterator(*this, Geom.FirstVisibleLinePos, yoffsetArg);
    }
    ConstIterator Last() const
    {
        return ConstIterator(*this, (UInt)Lines.size() - 1);
    }
    ConstIterator FindLineByTextPos(UPInt textPosArg) const
    {
        Iterator iterVar = const_cast<GFxTextLineBuffer *>(this)->FindLineByTextPos(textPosArg);
        return iterVar.GetConstIterator();
    }
    ConstIterator FindLineAtYOffset(Float yoffArg) const
    {
        return const_cast<GFxTextLineBuffer *>(this)->FindLineAtYOffset(yoffArg).GetConstIterator();
    }

    void SetVisibleRect(const GRectF &bndArg)
    {
        Geom.VisibleRect = bndArg;
    }

    Line *GetLine(UInt lineIdx);
    const Line *GetLine(UInt lineIdx) const;
    Line *InsertNewLine(UInt lineIdx, UInt glyphCount, UInt formatDataElementsCount, LineType lineType);
    void RemoveLines(UInt lineIdx, UInt num);
    static UInt CalcLineSize(UInt glyphCount, UInt formatDataElementsCount, LineType lineType);

    void SetFirstVisibleLine(UInt line);
    UInt GetFirstVisibleLineIndex() const
    {
        return Geom.FirstVisibleLinePos;
    }

    UInt GetVScrollOffsetInTwips() const;

    void SetHScrollOffset(UInt offset);
    UInt GetHScrollOffset() const
    {
        return Geom.HScrollOffset;
    }

    static bool ApplyMask(GFxDisplayContext &context, const GRenderer::Matrix &mat, const GRectF &rect);
    static void RemoveMask(GFxDisplayContext &context, const GRenderer::Matrix &mat, const GRectF &rect);
    static bool DrawMask(GFxDisplayContext &context, const GRenderer::Matrix &mat, const GRectF &rect,
                         GRenderer::SubmitMaskMode maskMode);

    void DrawUnderline(Float offx, Float offy, Float singleUnderlineHeight, Float singlePointWidth,
                       const GRectF &hscrolledViewRect, SInt lineLength, GFxTextHighlightInfo::UnderlineStyle style,
                       UInt32 color, const Matrix &globalMatrixDir, const Matrix &globalMatrixInv);

    void Display(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx, bool nextFrame,
                 const GFxTextFieldParam &param, const GFxTextHighlighter *phighlighter = NULL);

    template <class Pnt, class Rect> Pnt BufferToView(const Rect &viewRect, const Pnt &p)
    {
        Pnt dp(p);
        dp.x += Geom.VisibleRect.Left - viewRect.Left;
        dp.y += Geom.VisibleRect.Top - viewRect.Top;
        return dp;
    }
    template <class Pnt, class Rect> Pnt ViewToBuffer(const Rect &viewRect, const Pnt &p)
    {
        Pnt dp(p);
        dp.x -= Geom.VisibleRect.Left - viewRect.Left;
        dp.y -= Geom.VisibleRect.Top - viewRect.Top;
        return dp;
    }

    void InvalidateCache()
    {
        Geom.InvalidateCache();
    }
    void ValidateCache()
    {
        Geom.ValidateCache();
    }
    bool IsCacheInvalid() const
    {
        return Geom.IsCacheInvalid();
    }

    void SetBatchHasUnderline()
    {
        Geom.SetBatchHasUnderline();
    }
    void ClearBatchHasUnderline()
    {
        Geom.ClearBatchHasUnderline();
    }
    bool HasBatchUnderline() const
    {
        return Geom.HasBatchUnderline();
    }

    void SetStaticText()
    {
        Geom.SetStaticText();
    }
    bool IsStaticText() const
    {
        return Geom.IsStaticText();
    }

    bool IsLineVisible(UInt lineIndexArg) const
    {
        Float yOffsetVar = -Float(GetVScrollOffsetInTwips());
        return IsLineVisible(lineIndexArg, yOffsetVar);
    }
    bool IsLineVisible(UInt lineIndex, Float yOffset) const;
    bool IsPartiallyVisible(Float yOffset) const;

    void Scale(Float scaleFactor);

    SInt GetMinLineHeight() const;
#ifdef GFC_BUILD_DEBUG
    void Dump() const;
    void CheckIntegrity() const;
#else
    void Dump() const
    {
    }
    void CheckIntegrity() const
    {
    }
#endif

  public:
    GTL::garray<Line *> Lines;

    GFxBatchPackage *pBatchPackage;
    GFxFontCacheManagerImpl *pCacheManager;

    GFxLineBufferGeometry Geom;
    GFxTextFieldParam Param;

    GFxFillStyle DummyStyle;

    class TextLineAllocator
    {

      public:
        Line *AllocLine(UInt size, GFxTextLineBuffer::LineType lineType);
        void FreeLine(Line *ptr);
    } LineAllocator;

    GPtr<GFxDrawingContext> pUnderlineDrawing;
    UInt LastHScrollOffset;
};

inline GFxTextLineBuffer::ConstIterator GFxTextLineBuffer::Iterator::GetConstIterator() const
{
    ConstIterator citerVar(*pLineBuffer, CurrentPos, YOffset);
    citerVar.SetHighlighter(pHighlight);
    return citerVar;
}

inline bool GFxTextLineBuffer::ApplyMask(GFxDisplayContext &contextArg, const GRenderer::Matrix &matArg,
                                         const GRectF &rectArg)
{
    return GFxTextLineBuffer::DrawMask(contextArg, matArg, rectArg,
                                       (contextArg.MaskStackIndex == 0) ? GRenderer::Mask_Clear
                                                                        : GRenderer::Mask_Increment);
}

inline void GFxTextLineBuffer::RemoveMask(GFxDisplayContext &contextArg, const GRenderer::Matrix &matArg,
                                          const GRectF &rectArg)
{
    if (contextArg.MaskStackIndex == 0)
        contextArg.GetRenderer()->DisableMask();
    else
        GFxTextLineBuffer::DrawMask(contextArg, matArg, rectArg, GRenderer::Mask_Decrement);
}

void GFx_RecalculateRectToFit16Bit(GRenderer::Matrix &matrix, const GRectF &srcRect, GRectF *pdestRect);

#endif
