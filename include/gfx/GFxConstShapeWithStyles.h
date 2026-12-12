#ifndef INC_GFXCONSTSHAPEWITHSTYLES_H
#define INC_GFXCONSTSHAPEWITHSTYLES_H

// GFxConstShapeWithStyles: size 0x5C: the loader allocates 0x6C bytes (alloc at
// 0x00911843, vftable 0x00B48364) and this object is the member at +0x10; the
// ctor 0x0094CAA0 writes up to +0x58. It is built inside another object, not
// allocated alone: the call at 0x00911872 is ctor 0x0094CAA0 on the member at
// +0x10 of an object whose vftable is GFxConstShapeCharacterDef's (0x00B48364).
// RTTI base GFxConstShapeNoStyles, vftable 0x00B4C4D4, 20 slots. Destructor
// body 0x0094D180, deleting stub 0x0094D260.

#include "GFxConstShapeNoStyles.h"

class GFxConstShapeWithStyles : public GFxConstShapeNoStyles
{
  public:
    GFxConstShapeWithStyles() throw();  // 0x0094CAA0
    virtual ~GFxConstShapeWithStyles(); // slot 0, 0x0094D260

    virtual void vf01_00948970(GRectF *out) const; // 0x0094CB70
    virtual void vf02_00455850(const GRectF *in);  // 0x0094CB90: stores +0x4C
    virtual void Tessellate(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                            GFxScale9GridInfo *s9g) const;      // 0x0094C440
    virtual GTL::garray<GFxMeshSet *> *vf09_004137B0();         // 0x0094CBD0
    virtual const GFxFillStyle *vf10_00944580(UInt *num) const; // 0x0094CAF0
    virtual const GFxLineStyle *vf11_00944580(UInt *num) const; // 0x0094CB00
    virtual void vf12_009445C0(GFxDisplayParams *params) const; // 0x0094CB40
    virtual void vf13_00944590(const GFxFillStyle **fills, UInt *fillsNum, const GFxLineStyle **lines,
                               UInt *linesNum) const; // 0x0094CB10
    virtual void vf14_00455850(Float v);              // 0x0094CB60
    virtual Float vf15_00948960() const;              // 0x00A55CB0 (Stub::GetFloat_0x48): returns +0x48

    // Reads the shape and its styles (the base's Read into temporary style
    // arrays, then copied into the member arrays).
    void Read(GFxLoadProcess *p, GFxTagType tagType, UInt lenInBytes, bool withStyle); // 0x0094CC10
    // The pre-tessellation worker GFxConstShapeCharacterDef's slot 10 calls
    // (GFxShapeWithStyles' is 0x0094A830).
    void PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke); // 0x0094AA90

  public:
    GTL::garray<GFxMeshSet *> *pCachedMeshesS9g; // +0x34 (the destructor passes its address to
                                                 // 0x0094D0E0)
    GFxFillStyle *pFillStyles;                   // +0x38: elements are 0x28 bytes (dtor stride,
                                                 // 0x009CEB60 each), freed with 0x00419240
    GFxLineStyle *pLineStyles;                   // +0x3C: elements are 0x18 bytes, each destroyed
                                                 // through its virtual destructor
    UInt FillStylesNum;                          // +0x40
    UInt LineStylesNum;                          // +0x44
    Float MaxStrokeExtent;                       // +0x48, ctor stores the constant at 0x00AE752C (100.0f)
    GRectF RectBound;                            // +0x4C..+0x58, ctor zeroes
};

#endif
