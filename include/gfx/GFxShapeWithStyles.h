#ifndef INC_GFXSHAPEWITHSTYLES_H
#define INC_GFXSHAPEWITHSTYLES_H

// GFxShapeWithStyles: size 0x88 (alloc at 0x00923918, 0x00928649, 0x0092922E,
// 0x009DB831, 0x009DBBE3; ctor 0x0094CD30). RTTI base GFxShapeNoStyles, vftable
// 0x00B4C52C, 20 slots. Destructor body 0x0094D200 (deleting stub 0x0094D280).

#include "GFxShapeNoStyles.h"

class GFxShapeWithStyles : public GFxShapeNoStyles
{
    friend class GFxMorphCharacterDef;
    friend class GFxDrawingContext;

  public:
    bool HasStyles() const
    {
        return FillStyles.size() != 0 || LineStyles.size() != 0;
    }

    explicit GFxShapeWithStyles(UInt pageSize); // 0x0094CD30
    virtual ~GFxShapeWithStyles();              // slot 0, 0x0094D280

    virtual void vf01_00948970(GRectF *out) const; // 0x0094CE80: copies the floats at +0x78
    virtual void vf02_00455850(const GRectF *in);  // 0x0094CEB0: stores them at +0x78
    virtual void Tessellate(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                            GFxScale9GridInfo *s9g) const;      // 0x0094C470
    virtual GTL::garray<GFxMeshSet *> *vf09_004137B0();         // 0x0094CEF0
    virtual const GFxFillStyle *vf10_00944580(UInt *num) const; // 0x0094CDB0
    virtual const GFxLineStyle *vf11_00944580(UInt *num) const; // 0x0094CDD0
    virtual void vf12_009445C0(GFxDisplayParams *params) const; // 0x0094CE40
    virtual void vf13_00944590(const GFxFillStyle **fills, UInt *fillsNum, const GFxLineStyle **lines,
                               UInt *linesNum) const; // 0x0094CDF0
    virtual void vf14_00455850(Float v);              // 0x0094CD90: stores +0x74
    virtual Float vf15_00948960() const;              // 0x0094CDA0: returns +0x74

    // 0x0094CF30: the callee of GFxShapeCharacterDef's 0x0094D0A0 (image
    // resource, bitmap mode).
    void SetToImage(GFxImageResource *image, bool bilinear);

    // Callees of GFxShapeCharacterDef's forwarding slots 10 and 12 (the library leaves them unnamed).
    void PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke); // 0x0094A830

  protected:
    GTL::garray<GFxMeshSet *> *pCachedMeshesS9g; // +0x4C, ctor zeroes; slot 9 returns it; the
                                                 // destructor passes its address to 0x0094D0E0
    GFxPathAllocator StyleAllocator;             // +0x50 (0xC): ctor calls 0x00944860 with 0x1FE2; the
                                                 // destructor frees its pages (0x00944880)
    GFxFillStyleArray FillStyles;                // +0x5C: pointer, size, capacity (ctor zeroes
                                                 // three words; 0x009478A0 in the dtor)
    GFxLineStyleArray LineStyles;                // +0x68: pointer, size, capacity (0x00947970 in the dtor)
    Float MaxStrokeExtent;                       // +0x74, ctor stores the float constant at 0x00AE752C
                                                 // (100.0f)
    GRectF RectBound;                            // +0x78..+0x84, ctor zeroes; slots 1 and 2 read and write it
};

#endif
