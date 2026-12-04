#pragma once

#include "G2DA.h"
#undef DrawText // windows.h (through Resources.h) maps it to DrawTextA/W; the
                // member is DrawText
#include "Graphics/IFont.h"
#include "GraphicsStructures/FontGlyphBatch.h"

namespace Graphics
{
class MaterialObjectRef
{
  public:
    virtual void Slot0(int flags);
    virtual void Slot1();
    virtual void Slot2(void *, void *, int);
    bool SelectSemantic(void *);
    bool IsValid() const;
};
} // namespace Graphics
namespace GraphicsStructures
{
class Font : public Graphics::IFont
{
  public:
    Font(void *, int, int);
    virtual ~Font();
    virtual void DrawText(void *, int, int, unsigned int);
    virtual void LockVertexBuffer();
    virtual void Flush(void *);
    virtual void SetGlyphRects(float *);
    virtual void SetLeftOffset(int);
    virtual bool SetSizeA(int);
    void CreateMaterialInstance(void *);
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
    void *owner;
    char pad0[0x80C - 0x0C];
    int sizeA;
    int sizeB;
    Graphics::MaterialObjectRef *material;
};
} // namespace GraphicsStructures
