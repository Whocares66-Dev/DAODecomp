// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxCharacter.h"
template<> inline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>() { CheckProxy(); return GPtr<GFxASCharacter>(pObject); }
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxDisplayContext.h"

// Draws the yellow focus border around the currently focused character.
// FUNCTION: 0x00950DB0
void GFxMovieRoot::DisplayFocusRect(const GFxDisplayContext& context)
{
    GPtr<GFxASCharacter> focused = LastFocused;
    if (focused && IsShowingRect && focused->IsFocusRectEnabled())
    {
        GRenderer::Matrix worldMat = focused->GetWorldMatrix();
        GRectF localRect = focused->GetFocusRect();

        if (localRect.IsNull())
            return;

        if (!VisibleFrameRect.Intersects(worldMat.EncloseTransform(localRect)))
            if (!(context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
                return;

        GRenderer* renderer = context.GetRenderer();
        GRectF worldRect = worldMat.EncloseTransform(localRect);

        renderer->SetCxform(GRenderer::Cxform());
        renderer->SetMatrix(GRenderer::Matrix());

        static const UInt16 triIndices[24] = {
            0, 1, 2,  2, 1, 3,  2, 4, 5,  5, 4, 6,
            7, 3, 8,  8, 3, 9,  5, 9, 10, 10, 9, 11
        };

#define CLAMP_COORD(c) ((c > 32767) ? 32767.0f : ((c < -32768) ? -32768.0f : c))
#define CLAMP_PT(p) GPointF(CLAMP_COORD(p.x), CLAMP_COORD(p.y))

        GPointF corners[4];
        corners[0] = CLAMP_PT(worldRect.TopLeft());
        corners[1] = CLAMP_PT(worldRect.TopRight());
        corners[2] = CLAMP_PT(worldRect.BottomRight());
        corners[3] = CLAMP_PT(worldRect.BottomLeft());

#undef CLAMP_PT
#undef CLAMP_COORD

        GRenderer::VertexXY16i verts[12];
        verts[0].x  = (SInt16)corners[0].x;      verts[0].y  = (SInt16)corners[0].y;
        verts[1].x  = (SInt16)corners[1].x;      verts[1].y  = (SInt16)corners[1].y;
        verts[2].x  = (SInt16)corners[0].x;      verts[2].y  = (SInt16)corners[0].y + 40;
        verts[3].x  = (SInt16)corners[1].x;      verts[3].y  = (SInt16)corners[1].y + 40;
        verts[4].x  = (SInt16)corners[0].x + 40; verts[4].y  = (SInt16)corners[0].y + 40;
        verts[5].x  = (SInt16)corners[3].x;      verts[5].y  = (SInt16)corners[3].y - 40;
        verts[6].x  = (SInt16)corners[3].x + 40; verts[6].y  = (SInt16)corners[3].y - 40;
        verts[7].x  = (SInt16)corners[1].x - 40; verts[7].y  = (SInt16)corners[1].y + 40;
        verts[8].x  = (SInt16)corners[2].x - 40; verts[8].y  = (SInt16)corners[2].y - 40;
        verts[9].x  = (SInt16)corners[2].x;      verts[9].y  = (SInt16)corners[2].y - 40;
        verts[10].x = (SInt16)corners[3].x;      verts[10].y = (SInt16)corners[3].y;
        verts[11].x = (SInt16)corners[2].x;      verts[11].y = (SInt16)corners[2].y;

        renderer->SetVertexData(verts, 12, GRenderer::Vertex_XY16i);
        renderer->FillStyleColor(GColor(255, 255, 0, 255));
        renderer->SetIndexData(triIndices, 24, GRenderer::Index_16);
        renderer->DrawIndexedTriList(0, 0, 24, 0, 8);
        renderer->SetVertexData(0, 0, GRenderer::Vertex_None);
        renderer->SetIndexData(0, 0, GRenderer::Index_None);
    }
}
