#ifndef INC_GFXSHAPEBASE_H
#define INC_GFXSHAPEBASE_H

// GFxShapeBase: base of the shape data classes GFxShapeNoStyles,
// GFxConstShapeNoStyles, GFxShapeWithStyles and GFxConstShapeWithStyles. RTTI:
// base GNewOverrideBase, vftable 0x00B4C10C, 20 slots. These are separate from
// the GFxShapeCharacterDef family in GFxShape.h (that one has its own RTTI and
// vftables).
//
// Size 0x30: every derived class's allocation is the base size plus its own
// members (GFxConstShapeNoStyles 0x34 = 0x30 + one pointer, alloc at 0x0095DC05
// / 0x00963F4B; GFxShapeNoStyles 0x4C, 0x009639E6; GFxShapeWithStyles 0x88,
// 0x00923918). Constructor 0x0094B950 stores every member below.
// Slots the library leaves unnamed keep vfNN and the address of the base's
// implementation.

#include "GMemory.h"
#include "GRefCountBase.h"
#include "GContainers.h"
#include "GFxShape.h"

class GFxShapeBase : public GNewOverrideBase
{
  public:
    GFxShapeBase();          // 0x0094B950
    virtual ~GFxShapeBase(); // slot 0, 0x00949710 (deleting; body 0x00948940)

    // slot 1, 0x00948970: copies the four floats at +4 out (ret 4).
    virtual void vf01_00948970(GRectF *out) const;
    // slot 2, 0x00455850 (Stub::NoOp_4): ret 4, does nothing; the styled classes
    // override it to store the four floats.
    virtual void vf02_00455850(const GRectF *in);
    // slot 3: the library names every override PointTestLocal (0x0094C720,
    // 0x0094C540); ret 0xC.
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const = 0;
    // slot 4: ret 0x10 (4 arguments).
    virtual void Tessellate(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                            GFxScale9GridInfo *s9g) const = 0;
    // slot 5: ret 4 (one out pointer: NoStyles 0x009482B0 writes a 4-float
    // rectangle).
    virtual void ComputeBound(GRectF *out) const = 0;
    // slot 6: ret 8 (0x0094C420 MakeCompoundShape(GCompoundShape*, Float) const).
    virtual void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const = 0;
    // slot 7: ret 0 (0x00948C70 -> 0x00947E20 ComputeGeometryHash).
    virtual UInt32 vf07() const = 0;
    // slot 8: ret 4 (one argument).
    virtual bool vf08(const GFxShapeBase &other) const = 0;
    // slot 9, 0x004137B0 (Stub::ReturnZero); the styled classes return their
    // member at +0x4C / +0x34.
    virtual GTL::garray<GFxMeshSet *> *vf09_004137B0();
    // slots 10 and 11, 0x00944580 (shared body): ret 4, store 0 through the
    // argument, return 0.
    virtual const GFxFillStyle *vf10_00944580(UInt *num) const;
    virtual const GFxLineStyle *vf11_00944580(UInt *num) const;
    // slot 12, 0x009445C0: ret 4, zeroes the argument's words +4, +8, +0x48,
    // +0x4C (the display parameter block).
    virtual void vf12_009445C0(GFxDisplayParams *params) const;
    // slot 13, 0x00944590: ret 0x10, stores 0 through its four pointer arguments.
    virtual void vf13_00944590(const GFxFillStyle **fills, UInt *fillsNum, const GFxLineStyle **lines,
                               UInt *linesNum) const;
    // slot 14, 0x00455850 (NoOp_4): ret 4 (the styled classes store a float at
    // +0x74 / +0x48).
    virtual void vf14_00455850(Float v);
    // slot 15, 0x00948960: returns the float constant at 0x00AE752C (100.0f, the
    // same constant the styled ctors store).
    virtual Float vf15_00948960() const;
    // slot 16: ret 0 (NoStyles: address of the block at +0x3C; ConstNoStyles: the
    // pointer at +0x30).
    virtual const void *GetPathData() const = 0;
    // slot 17: ret 0, returns 1 for NoStyles (0x0079B310 Stub::ReturnOne) and 0
    // for the Const variants.
    virtual UInt vf17() const = 0;
    // slot 18: ret 8; NoStyles 0x00945AD0 stores [+0x44] and [+0x40] through its
    // two out pointers.
    virtual void GetShapeAndPathCounts(UInt *shapes, UInt *paths) const = 0;

    class PathsIterator : public GRefCountBase<PathsIterator>
    {
      public:
        struct StateInfo
        {
            enum StateType
            {
                St_Setup = 0,
                St_NewPath = 1,
                St_NewShape = 2,
                St_Edge = 3,
                St_End = 4
            };
            StateType State;
            union {
                struct
                {
                    Float MoveX, MoveY;
                    UInt Fill0, Fill1, Line;
                } Setup;
                struct
                {
                    Float Cx, Cy, Ax, Ay;
                    bool Curve;
                } Edge;
            };
        };

        virtual bool GetNext(StateInfo *pinfo) = 0;
    };

    // slot 19: ret 0, returns a newly allocated path iterator (library:
    // GFxVirtualPathIterator<...>).
    virtual PathsIterator *GetPathsIterator() const = 0;

    // The shape is reference counted through +0x18 (GPtr<GFxShapeWithStyles> in
    // the text image descriptor and the drawing context); both calls are
    // out-of-line in the exe, Release is 0x00948990 (the library leaves it
    // unnamed).
    void AddRef();
    void Release();

    // Deletes the cached mesh sets and resets the cache key (called by the destructor body and
    // GFxDrawingContext::AcquirePath 0x009DBC80).
    void ResetCache(); // 0x009471D0

    enum Flags
    {
        Flags_TexturedFill = 1,
        Flags_Sfactor20 = 2,
        Flags_LocallyAllocated = 4,
        Flags_NonZeroFill = 8,
        Flags_ValidBounds = 0x10,
        Flags_StylesSupport = 0x40,
        Flags_S9GSupport = 0x80
    };

    bool HasTexturedFill() const
    {
        return (Flags2C & Flags_TexturedFill) != 0;
    }
    void SetValidBoundsFlag(bool flag = true)
    {
        (flag) ? Flags2C |= Flags_ValidBounds : Flags2C &= ~Flags_ValidBounds;
    }
    void SetRectBoundsLocal(const GRectF &r)
    {
        vf02_00455850(&r);
    }
    void SetMaxStrokeExtent(Float v)
    {
        vf14_00455850(v);
    }

    void Display(GFxDisplayContext &context, GFxCharacter *inst); // 0x0094C8F0
    void Display(GFxDisplayParams &params, bool edgeAADisabled,
                 GFxCharacter *inst); // 0x0094B9A0

    template <class PathData>
    void TessellatePaths(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g,
                         Float margin) const;

    // Tessellates the collected paths into the mesh set (0x009489C0).
    void TessellateImpl(GFxMeshSet *mesh, GCompoundShape *cs, GFxDisplayContext &context, GFxScale9GridInfo *s9g) const;
    int SelectSingleTexturedFill(const GCompoundShape *cs) const; // 0x009461D0

  public:
    GRectF Bound;               // +0x04..+0x10, ctor 0x0094B950 stores 0.0f; slot 1 copies them
                                // out
    int PreTessellatedScaleKey; // +0x14, ctor stores 0x7FFFFFFF
    GAtomicInt<SInt> RefCount;  // +0x18, the ctor's RefCount(1) stores through InterlockedExchange; Release
                                // 0x00948990 does InterlockedExchangeAdd(-1) and, at zero, the
                                // virtual deleting destructor
    GPodVectorAdaptiveBounds<GFxMeshSet *> CachedMeshes; // +0x1C..+0x28
    UByte Flags2C;         // +0x2C, 0; the styled ctors (0x0094CD30, 0x0094CAA0) OR in 0xC0
    UByte HintedGlyphSize; // +0x2D, 0
                           // +0x2E..+0x2F: padding (the base is 0x30 from the derived allocation sizes)
};

#endif
