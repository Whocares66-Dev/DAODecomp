#ifndef INC_GFXSHAPECHARACTERDEF_H
#define INC_GFXSHAPECHARACTERDEF_H

// GFxShapeCharacterDef, as the exe has it (GFxShape.h holds the path and style
// classes). RTTI (vftable 0x00B48F7C, 21 slots): GFxShapeCharacterDef :
// GFxShapeBaseCharacterDef : GFxCharacterDef : GFxResource. The
// loader/constructor 0x0091C750 allocates 0x98 bytes (alloc at 0x0091C77C): the
// 0x10-byte resource part plus a GFxShapeWithStyles (0x88) member at +0x10,
// built with page size 0x1FE2. Every slot from 3 on forwards to that member
// (add ecx,0x10 and a call or tail jump); slots 15 and 16 return its address
// (Stub::GetAddress_0x10). The shape data classes themselves (path packer,
// iterators, styles) are in GFxShape.h, GFxShapeBase.h and their derived
// headers; the earlier SDK-layout classes GFxShapeNoStylesDef,
// GFxConstShapeNoStylesDef, GFxShapeWithStylesDef and
// GFxConstShapeWithStylesDef do not exist in the exe (they are
// GFxShapeNoStyles, GFxConstShapeNoStyles, GFxShapeWithStyles,
// GFxConstShapeWithStyles). The sibling GFxConstShapeCharacterDef (0x6C,
// vftable 0x00B48364) is in include/GFxConstShapeCharacterDef.h.

#include "GFxShape.h"
#include "GFxShapeBaseCharacterDef.h"
#include "GFxShapeWithStyles.h"
class GCompoundShape;

class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef
{
  public:
    GFxShapeCharacterDef() throw() : shape(0x1FE2)
    {
    }

    // slot 0, 0x00918340 (deleting): the destructor is the implicit one. The
    // deleting destructor and ~GFxMorphCharacterDef (0x0095DC80) inline it
    // (the shape member's destructor) without storing this class's vftable.
    // slot 1 (0x00910080) is inherited.
    virtual UInt GetResourceTypeCode() const // slot 2, 0x009106F0
    {
        return MakeTypeCode(RT_ShapeDef);
    }
    virtual void Display(GFxDisplayContext &context,
                         GFxCharacter *inst); // slot 3, 0x0094D0C0
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0,
                                   const GFxCharacter *pinst = 0) const; // slot 4, 0x0094D0B0
    virtual GRectF GetBoundsLocal() const;                               // slot 5, 0x00918370: the four floats at +0x14
    virtual GRectF GetRectBoundsLocal() const;                           // slot 6, 0x00918320: shape slot 1
    virtual UInt GetVersion() const;                                     // slot 7, 0x004137B0 (Stub::ReturnZero)
    virtual GFxCharacter *CreateCharacterInstance(GFxASCharacter *pparent, GFxResourceId rid,
                                                  GFxMovieDefImpl *pbindingImpl); // slot 8, 0x0095B9C0

    // Slots 9..20 forward to the member's virtual slots and functions (the
    // library leaves them unnamed).
    virtual void vf09_00910930(const GRectF *in) // shape slot 2
    {
        shape.vf02_00455850(in);
    }
    virtual void vf10_0094C4C0(Float masterScale,
                               const GFxRenderConfig &config); // calls 0x0094A830(value, arg, 100.0f), ret 8
    virtual void vf11_00948CD0(GRectF *out) const;             // tail jump 0x009482B0
    virtual void vf12_0094C4A0(GCompoundShape * value,
                               Float amount);                            // calls 0x0094A7D0, ret 8
    virtual UInt32 vf13_00948CE0() const;                                // tail jump 0x00947E20 (the geometry hash)
    virtual bool vf14_00948CF0(const GFxShapeCharacterDef *other) const; // 0x00947F50(other's slot 15 result), ret 4
    virtual GFxShapeWithStyles *vf15_00818630();                         // Stub::GetAddress_0x10
    virtual const GFxShapeWithStyles *vf16_00818630() const;             // Stub::GetAddress_0x10
    virtual void *vf17_00945EB0() const;                                 // shape slot 19 (path iterator)
    virtual const UByte *vf18_00910940() const                           // shape slot 16
    {
        return shape.vf16();
    }
    virtual UInt vf19_00910950() const // shape slot 17
    {
        return shape.vf17();
    }
    virtual void vf20_00910960(UInt *a, UInt *b) const // shape slot 18
    {
        shape.vf18(a, b);
    }

    // 0x0094D0A0 forwards to the member's 0x0094CF30.
    void SetToImage(GFxImageResource *image, bool bilinear);

    static void ApplyScale9Grid(GCompoundShape *shape, const GFxScale9GridInfo &sg);

  public:
    GFxShapeWithStyles shape; // +0x10 (0x88)
};

typedef char GFxShapeCharacterDef_size_check[sizeof(GFxShapeCharacterDef) == 0x98 ? 1 : -1];

#endif
