#ifndef INC_GFXCONSTSHAPENOSTYLES_H
#define INC_GFXCONSTSHAPENOSTYLES_H

// GFxConstShapeNoStyles: size 0x34 (alloc 0x34 at 0x0095DC05, 0x0095DC2C,
// 0x00963F4B, 0x00964446; each site runs the base ctor 0x0094B950, stores the
// vftable 0x00B4C47C and zeroes +0x30). RTTI base GFxShapeBase; 20 slots. There
// is no constructor of its own: the exe inlines the two stores at each site.

#include "GFxShapeBase.h"

class GFxConstShapeNoStyles : public GFxShapeBase
{
  public:
    GFxConstShapeNoStyles() : pPaths(0)
    {
    }
    virtual ~GFxConstShapeNoStyles(); // slot 0, 0x00949710 (shared with the base)

    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape,
                                   const GFxCharacter *pinst) const; // slot 3, 0x0094CA80 (forwards to 0x0094C540)
    virtual void vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                      GFxScale9GridInfo *s9g) const; // 0x0094C300
    virtual void ComputeBound(GRectF *out) const;    // 0x00949730 -> 0x00948F80
    virtual void MakeCompoundShape(GCompoundShape *cs,
                                   Float tolerance) const; // 0x0094C330
    virtual UInt32 vf07() const;                           // 0x009469F0
    virtual bool vf08(const GFxShapeBase &other) const;    // 0x00948B90
    virtual const UByte *vf16() const;                     // 0x004431A0: returns pPaths
    virtual UInt vf17() const;                             // 0x004137B0 (Stub::ReturnZero)
    virtual void vf18(UInt *a, UInt *b) const;             // 0x00946A10
    virtual PathsIterator *GetPathsIterator() const;       // 0x0094A1E0

    GFxSwfPathData::PathsIterator GetNativePathsIterator() const
    {
        return GFxSwfPathData::PathsIterator(this);
    }
    UInt32 ComputeGeometryHash() const;       // 0x00948830
    void ComputeBoundImpl(GRectF *out) const; // 0x00948F80: the bounds worker slot 5 forwards to
    // Workers the slots 4, 8 and 6 forward to.
    void FUN_0094A480(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g,
                      Float margin) const;                                 // 0x0094A480
    bool IsEqualGeometryImpl(const GFxShapeBase *other) const;             // 0x00947B00
    void MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const; // 0x0094A5E0
    bool PointTestLocal(const GPointF &pt, bool testShape,
                        const GFxCharacter *pinst) const; // 0x0094C540
    // PointTestLocal's worker (its only caller): the even-odd fill test over the
    // native paths and, when the shape has line styles, the generated strokes
    // (ret 0x10).
    bool PointTestLocalImpl(GFxSwfPathData::PathsIterator &it, const GFxScale9GridInfo *s9g, Float x,
                            Float y) const; // 0x0094ACA0
    void Read(GFxLoadProcess *p, GFxTagType tagType, UInt lenInBytes, bool withStyle,
              GFxPathAllocator *pathAllocator = NULL); // 0x0094C350
    void Read(GFxLoadProcess *p, GFxTagType tagType, UInt lenInBytes, bool withStyle, GFxFillStyleArray *fillStyles,
              GFxLineStyleArray *lineStyles,
              GFxPathAllocator *pathAllocator = NULL); // 0x00949740

  protected:
    const UByte *pPaths; // +0x30
};

#endif
