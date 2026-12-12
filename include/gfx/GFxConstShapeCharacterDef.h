#ifndef INC_GFXCONSTSHAPECHARACTERDEF_H
#define INC_GFXCONSTSHAPECHARACTERDEF_H

// GFxConstShapeCharacterDef: the shape definition the DefineShape loader
// (GFx_DefineShapeLoader 0x009117E0) builds. RTTI GFxConstShapeCharacterDef :
// GFxShapeBaseCharacterDef : GFxCharacterDef : GFxResource; vftable 0x00B48364,
// 21 slots. 0x6C bytes: the 0x10-byte resource part and a
// GFxConstShapeWithStyles (0x5C) member at +0x10. Its slots are the ones of the
// sibling GFxShapeCharacterDef (GFxShapeCharacterDef.h): slots 2-9 and 15-20
// share their bodies with it (identical code, one exe function each), slots
// 10-14 have their own because the member's type differs.

#include "GFxShapeBaseCharacterDef.h"
#include "GFxConstShapeWithStyles.h"

class GFxRenderConfig;
class GFxLoadProcess;
struct GFxTagInfo;

class GFxConstShapeCharacterDef : public GFxShapeBaseCharacterDef
{
  public:
    // Inlined into GFx_DefineShapeLoader (it writes only this class's vftable).
    GFxConstShapeCharacterDef() throw()
    {
    }

    // slot 0 (the scalar deleting destructor 0x00910970) is the implicit destructor;
    // slot 1 (0x00910080) is inherited.
    virtual UInt GetResourceTypeCode() const // slot 2, 0x009106F0 (shared)
    {
        return MakeTypeCode(RT_ShapeDef);
    }
    virtual void Display(GFxDisplayContext &context,
                         GFxCharacter *inst); // slot 3, 0x0094D0C0 (shared)
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0,
                                   const GFxCharacter *pinst = 0) const; // slot 4, 0x0094D0D0
    virtual GRectF GetBoundsLocal() const;                               // slot 5, 0x00918370 (shared)
    virtual GRectF GetRectBoundsLocal() const;                           // slot 6, 0x00918320 (shared)
    virtual UInt GetVersion() const;                                     // slot 7, 0x004137B0 (Stub::ReturnZero)
    virtual GFxCharacter *CreateCharacterInstance(GFxASCharacter *pparent, GFxResourceId rid,
                                                  GFxMovieDefImpl *pbindingImpl); // slot 8, 0x0095B9C0 (shared)

    // Slots 9..20 forward to the member (the library leaves them unnamed; the
    // names follow GFxShapeCharacterDef's).
    virtual void vf09_00910930(const GRectF *in) // shared
    {
        shape.vf02_00455850(in);
    }
    virtual void vf10_0094C510(Float masterScale, const GFxRenderConfig &config); // 0x0094C510
    virtual void vf11_0094A470(GRectF *out) const;                                // 0x0094A470
    virtual void vf12_0094C4F0(GCompoundShape *cs, Float tolerance);              // 0x0094C4F0
    virtual UInt32 vf13_00948D10() const;                                         // 0x00948D10
    virtual bool vf14_00948D20(const GFxConstShapeCharacterDef *other) const;     // 0x00948D20
    virtual GFxConstShapeWithStyles *GetShape();                                  // Stub::GetAddress_0x10
    virtual const GFxConstShapeWithStyles *GetShape() const;                      // Stub::GetAddress_0x10
    virtual GFxShapeBase::PathsIterator *GetPathsIterator() const;                // 0x00945EB0 (shared)
    virtual const void *GetPathData() const                                       // 0x00910940 (shared)
    {
        return shape.GetPathData();
    }
    virtual UInt vf19_00910950() const // shared
    {
        return shape.vf17();
    }
    virtual void GetShapeAndPathCounts(UInt *shapes, UInt *paths) const // shared
    {
        shape.GetShapeAndPathCounts(shapes, paths);
    }

    GFxConstShapeWithStyles shape; // +0x10
};

#endif
