// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

// FUNCTION: 0x009DA7E0
void GFxFontCompactor::EndGlyph(bool mergeContours)
{
    GlyphInfoType glyphInfo;
    glyphInfo.GlyphCode = (UInt16)FontNumGlyphs;
    glyphInfo.AdvanceX = 0;
    glyphInfo.GlobalOffset = Encoder.GetSize();

    if (TmpContours.size())
    {
        normalizeLastContour();
    }

    {
        int x1, y1, x2, y2;
        computeBounds(&x1, &y1, &x2, &y2);
        Encoder.WriteSInt30(x1);
        Encoder.WriteSInt30(y1);
        Encoder.WriteSInt30(x2);
        Encoder.WriteSInt30(y2);
    }
    Encoder.WriteUInt15(TmpContours.size());

    bool newContour = false;
    if (TmpContours.size())
    {
        for (UInt i = 0; i < TmpContours.size(); ++i)
        {
            const ContourType& c = TmpContours[i];
            UInt numEdges = 0;
            for (UInt j = 1; j < c.DataSize; ++j)
            {
                ++numEdges;
                if (TmpVertices[c.DataStart + j].x & 1)
                    ++j;
            }

            const VertexType& v0 = TmpVertices[c.DataStart];
            int x = v0.x >> 1;
            int y = v0.y;
            Encoder.WriteSInt30(x);
            Encoder.WriteSInt30(y);
            UInt contourStart = Encoder.GetSize();
            Encoder.WriteUInt30(numEdges << 1);

            for (UInt j = 1; j < c.DataSize; ++j)
            {
                const VertexType& v1 = TmpVertices[c.DataStart + j];
                if (v1.x & 1)
                {
                    const VertexType& v2 = TmpVertices[c.DataStart + ++j];
                    int cx = v1.x >> 1;
                    int cy = v1.y;
                    int ax = v2.x >> 1;
                    int ay = v2.y;
                    Encoder.WriteQuad(cx - x, cy - y, ax - cx, ay - cy);
                    x = ax;
                    y = ay;
                }
                else
                {
                    int ax = v1.x >> 1;
                    int ay = v1.y;
                    if (ax == x)
                        Encoder.WriteVLine(ay - y);
                    else if (ay == y)
                        Encoder.WriteHLine(ax - x);
                    else
                        Encoder.WriteLine(ax - x, ay - y);
                    x = ax;
                    y = ay;
                }
            }

            if (mergeContours)
            {
                ContourKeyType key(this, computeContourHash(contourStart), contourStart);
                const ContourKeyType* found = ContourHash.get(key);
                if (found)
                {
                    Encoder.CutAt(contourStart);
                    Encoder.WriteUInt30((found->DataStart << 1) | 1);
                }
                else
                {
                    ContourHash.add(key);
                    newContour = true;
                }
            }
        }
    }

    ++FontNumGlyphs;

    UInt glyphStart = glyphInfo.GlobalOffset;
    if (mergeContours && !newContour)
    {
        GlyphKeyType key(this, computeGlyphHash(glyphStart), glyphStart);
        const GlyphKeyType* found = GlyphHash.get(key);
        if (found)
        {
            Encoder.CutAt(glyphStart);
            glyphInfo.GlobalOffset = found->DataStart;
        }
        else
        {
            GlyphHash.add(key);
        }
    }

    FontTotalGlyphBytes += Encoder.GetSize() - glyphStart;
    Encoder.UpdateUInt32Fixlen(FontMetricsPos, FontNumGlyphs);
    Encoder.UpdateUInt32Fixlen(FontMetricsPos + 4, FontTotalGlyphBytes);
    GlyphInfoTable.add(glyphInfo);
}
