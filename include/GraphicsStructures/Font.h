#pragma once

#include "G2DA.h"
#undef DrawText // windows.h (through Resources.h) maps it to DrawTextA/W; the
                // member is DrawText
#include "Graphics/IFont.h"
#include "GraphicsStructures/FontGlyphBatch.h"
namespace Graphics { class GraphicsDriver; }

namespace Graphics
{
class MaterialObjectInstance;
} // namespace Graphics
namespace GraphicsStructures
{
class Font : public Graphics::IFont
{
  public:
    Font(Graphics::GraphicsDriver *, int, int);
    virtual ~Font();
    virtual void DrawText(const ECBase::ECString *, int, int, const float *);
    virtual void LockVertexBuffer();
    virtual void Flush(Renderer::RenderContext *);
    virtual void SetGlyphRects(float *);
    virtual void SetLeftOffset(int);
    virtual bool SetSizeA(int);
    void CreateMaterialInstance(const ECBase::ECString *);
    void LoadDefinition();
    static ECBase::ECString s_defaultSemanticName;
    static ECBase::ECString s_defaultMaterialName;
    static ECBase::ECString s_defaultDefinitionName;

    __forceinline FontGlyphBatch *GetGlyphBatch() const
    {
        return glyphBatch;
    }
    __forceinline unsigned int GetViewportHeight() const
    {
        return sizeA;
    }

  private:
    FontGlyphBatch *glyphBatch;
    Graphics::GraphicsDriver *owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    Graphics::MaterialObjectInstance *material;
};
} // namespace GraphicsStructures
