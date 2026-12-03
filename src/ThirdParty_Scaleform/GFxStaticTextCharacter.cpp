// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStaticTextCharacter.h"
#include "gfx/GFxText.h"
#include "gfx/GFxMovieDef.h"

// NONMATCHING: 9 bytes differ; two independent stack loads (esi, ebp) scheduled in swapped order (declaration-count tie)
// FUNCTION: 0x00943490
GFxStaticTextCharacter::GFxStaticTextCharacter(GFxStaticTextCharacterDef *pdef, GFxMovieDefImpl *pbindingDefImpl,
                                               GFxASCharacter *pparent, GFxResourceId id)
    : GFxGenericCharacter(pdef, pparent, id)
{
    GMatrix2D m = pdef->MatrixPriv;
    m.Invert();
    GRectF bounds = m.EncloseTransform(pdef->TextRect);

    for (UInt i = 0, n = pdef->TextRecords.GetSize(); i < n; ++i)
    {
        GFxStaticTextRecord *prec = pdef->TextRecords.Records[i];
        GFxResourceBindData fontData = pbindingDefImpl->GetResourceBinding().GetResourceData(prec->pFont);
        GFxFontResource *pfont = (GFxFontResource *)fontData.pResource.GetPtr();
        if (!pfont)
        {
            GFxLog *plog = pbindingDefImpl->GetLog();
            if (plog)
                plog->LogError("Error: text style with undefined font; FontId = %d\n", prec->FontId);
            return;
        }
        if (!pdef->HasInstances())
        {
            GFxImportData *pimport = pbindingDefImpl->GetDataDef()->GetFirstImport();
            while (pimport)
            {
                for (UInt j = 0; j < pimport->Imports.size(); ++j)
                {
                    if (pimport->Imports[j].BindIndex == prec->pFont.GetBindIndex())
                    {
                        GFxLog *plog = pbindingDefImpl->GetLog();
                        if (plog)
                            plog->LogWarning("Warning: static text uses imported font! "
                                             "FontId = %d, import name = %s\n",
                                             prec->FontId, pimport->Imports[j].SymbolName.ToCStr());
                    }
                }
                pimport = pimport->pNext;
            }
        }

        GPtr<GFxFontHandle> pfontHandle = *new GFxFontHandle(NULL, pfont);
        UInt glyphsCount = (UInt)prec->Glyphs.size();
        GFxTextLineBuffer::Line *pline;
        if (glyphsCount <= 255)
            pline = TextGlyphRecords.InsertNewLine(i, glyphsCount, 2, GFxTextLineBuffer::Line8);
        else
            pline = TextGlyphRecords.InsertNewLine(i, glyphsCount, 2, GFxTextLineBuffer::Line32);

        GPointF offset = prec->Offset;
        offset.Offset(-bounds.Left, -bounds.Top);
        pline->SetOffset(offset);
        pline->SetDimensions(0, 0);

        GFxTextLineBuffer::GlyphInserter gins(pline->GetGlyphs(), glyphsCount, pline->GetFormatData());
        for (UInt j = 0; j < glyphsCount; ++j, ++gins)
        {
            GFxTextLineBuffer::GlyphEntry &glyph = gins.GetGlyph();
            glyph.SetIndex(prec->Glyphs[j].GlyphIndex);
            glyph.SetAdvance((SInt)prec->Glyphs[j].GlyphAdvance);
            glyph.SetFontSize((UInt)GFC_TWIPS_TO_PIXELS(prec->TextHeight));
            if (j == 0)
            {
                gins.AddFont(pfontHandle);
                gins.AddColor(prec->Color);
            }
        }
    }

    TextGlyphRecords.SetVisibleRect(bounds);
    TextGlyphRecords.SetStaticText();
    Filter.SetDefaultShadow();
    pdef->SetHasInstances();
}

// FUNCTION: 0x00943AB0
void GFxStaticTextCharacter::AdvanceFrame(bool nextFrame, Float)
{
    if (nextFrame)
        Flags |= 2;
    else
        Flags &= ~2;
}

// FUNCTION: 0x00943AE0
void GFxStaticTextCharacter::SetFilters(const GFxTextFilter &f)
{
    Filter = f;
}

// FUNCTION: 0x009431C0 GFxTextLineBuffer::GlyphEntry::SetAdvance
