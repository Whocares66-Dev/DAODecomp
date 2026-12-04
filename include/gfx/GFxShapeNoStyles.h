#ifndef INC_GFXSHAPENOSTYLES_H
#define INC_GFXSHAPENOSTYLES_H

// GFxShapeNoStyles: size 0x4C (alloc at 0x009639E6, 0x00963B86, 0x00975196,
// 0x00975898, ctor 0x0094C380). RTTI base GFxShapeBase, vftable 0x00B4C424, 20
// slots.

#include "GFxShapeBase.h"

class GFxShapeNoStyles : public GFxShapeBase
{
    friend class GFxPathData::PathsIterator;

  public:
    explicit GFxShapeNoStyles(UInt pageSize); // 0x0094C380
    // slot 0 (the scalar deleting destructor 0x0094C3C0) is the implicit destructor.

    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape,
                                   const GFxCharacter *pinst) const; // slot 3, 0x0094CA90 (forwards to 0x0094C720)
    virtual void vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                      GFxScale9GridInfo *s9g) const; // 0x0094C3F0
    virtual void ComputeBound(GRectF *out) const;    // 0x00948C90 -> 0x009482B0
    virtual void MakeCompoundShape(GCompoundShape *cs,
                                   Float tolerance) const; // 0x0094C420
    virtual UInt32 vf07() const;                           // 0x00948C70 -> 0x00947E20
    virtual bool vf08(const GFxShapeBase &other) const;    // 0x00948C80 -> 0x00947F50
    virtual const UByte *vf16() const;                     // 0x0094C3B0, address of the path block at +0x30
    virtual UInt vf17() const;                             // 0x0079B310 (Stub::ReturnOne)
    virtual void vf18(UInt *a,
                      UInt *b) const;                // 0x00945AD0: *a = +0x44, *b = +0x40
    virtual PathsIterator *GetPathsIterator() const; // 0x00948CA0

    void AddPath(GFxPathPacker *p)
    {
        if (!p->IsEmpty())
            p->Pack(&PathAllocator, &Paths);
    }
    // Packs an empty path with the new-shape flag set (out of line in the exe).
    void StartNewShape();                                     // 0x009DBC30
    UInt32 ComputeGeometryHash() const;                       // 0x00947E20
    bool GetBoundsAndCounts(const GFxShapeBase &other) const; // 0x00947F50
    void ComputeBoundImpl(GRectF *out) const;                 // 0x009482B0
    // Workers slots 4 and 6 forward to (the library leaves them unnamed).
    void FUN_0094A640(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g,
                      Float margin) const;                                 // 0x0094A640
    void MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const; // 0x0094A7D0
    bool PointTestLocal(const GPointF &pt, bool testShape,
                        const GFxCharacter *pinst) const; // 0x0094C720
    bool PointTestLocalImpl(GFxPathData::PathsIterator &it, const GFxScale9GridInfo *s9g, Float x,
                            Float y) const; // 0x0094B2E0

  protected:
    GFxPathAllocator PathAllocator; // +0x30 (0xC): ctor 0x0094C380 calls
                                    // 0x00944860 with the page size argument
    GFxPathData::PathsInfo Paths;   // +0x3C pPaths, +0x40 PathsCount, +0x44 ShapesCount, +0x48 UInt16
                                    // page offset (ctor zeroes them)
};

#endif
