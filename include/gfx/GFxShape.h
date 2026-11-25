#ifndef INC_GFXSHAPE_H
#define INC_GFXSHAPE_H

#include "GFxStyles.h"
#include "GContainers.h"
#include "GFxScale9Grid.h"
#include "GFxShapeBaseCharacterDef.h"

class GFxConstShapeNoStylesDef;
class GFxShapeNoStylesDef;
class GFxShapeCharacterDef;

class GCompoundShape;
class GFxMeshSet;
class GFxCharacter;
class GFxStream;

typedef GTL::garray<GFxFillStyle> GFxFillStyleArray;
typedef GTL::garray<GFxLineStyle> GFxLineStyleArray;

struct GFxDisplayParams
{
    GFxDisplayContext& Context;
    const GFxFillStyle* pFillStyles;
    const GFxLineStyle* pLineStyles;
    GRenderer::Matrix Mat;
    GRenderer::Cxform Cx;
    GRenderer::BlendType Blend;
    UInt FillStylesNum;
    UInt LineStylesNum;

    GFxDisplayParams(GFxDisplayContext& ctxtArg) : Context(ctxtArg), pFillStyles(NULL), pLineStyles(NULL)
    {
        FillStylesNum = LineStylesNum = 0;
    }
    GFxDisplayParams(GFxDisplayContext& ctxtArg,
    const GRenderer::Matrix& matArg,
    const GRenderer::Cxform& cxArg,
    GRenderer::BlendType blendArg,
    const GFxFillStyle* fillStylesArg = NULL, UPInt fillStylesNumArg = 0,
    const GFxLineStyle* lineStylesArg = NULL, UPInt lineStylesNumArg = 0) :
    Context(ctxtArg), pFillStyles(fillStylesArg), pLineStyles(lineStylesArg), Mat(matArg),
    Cx(cxArg), Blend(blendArg), FillStylesNum((UInt)fillStylesNumArg), LineStylesNum((UInt)lineStylesNumArg)
    {}

    GFxDisplayParams(GFxDisplayContext& ctxtArg,
    const GRenderer::Matrix& matArg,
    const GRenderer::Cxform& cxArg,
    GRenderer::BlendType blendArg,
    const GFxFillStyleArray& fillStylesArg,
    const GFxLineStyleArray& lineStylesArg) :
    Context(ctxtArg), pFillStyles(fillStylesArg.size() ? &fillStylesArg[0] : NULL),
    pLineStyles(lineStylesArg.size() ? &lineStylesArg[0] : NULL), Mat(matArg),
    Cx(cxArg), Blend(blendArg), FillStylesNum((UInt)fillStylesArg.size()), LineStylesNum((UInt)lineStylesArg.size())
    {}

    GFxDisplayParams& operator=(const GFxDisplayParams&) { GASSERT(0); return *this; }
};

struct GFxPathConsts
{
    enum StyleFlag
    {
        Style_None = GFC_MAX_UINT,
    };
    enum
    {
        PathTypeMask = 0x1
    };
    enum
    {
        Path8EdgesCountMask = 0x6,
        Path8EdgesCountShift = 1,
        Path8EdgeTypesMask = 0x78,
        Path8EdgeTypesShift = 3,

        PathSizeMask = 0x6,
        PathSizeShift = 1,
        PathEdgeSizeMask = 0x8,
        PathEdgeSizeShift = 3,
        PathEdgesCountMask = 0xF0,
        PathEdgesCountShift = 4
    };
};

class GFxPathAllocator : public GNewOverrideBase
{
    public:
    enum { Default_PageBufferSize = 8192-2 - 8-4 -16};

    private:
    struct Page
    {
        Page* pNext;
        UInt32 PageSize;

        UByte* GetBufferPtr() { return ((UByte*)(&PageSize + 1)); }
        UByte* GetBufferPtr(UInt freeBytesArg) { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytesArg; }
        const UByte* GetBufferPtr() const { return ((UByte*)(&PageSize + 1)); }
        const UByte* GetBufferPtr(UInt freeBytesArg) const { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytesArg; }
    };
    Page *pFirstPage, *pLastPage;
    UInt16 FreeBytes;
    UInt16 DefaultPageSize;
    public:
    GFxPathAllocator(UInt pageSize = Default_PageBufferSize);
    ~GFxPathAllocator();

    UByte* AllocPath(UInt edgesDataSize, UInt pathSize, UInt edgeSize);
    UByte* AllocRawPath(UInt32 sizeInBytes);
    UByte* AllocMemoryBlock(UInt32 sizeForCurrentPage, UInt32 sizeInNewPage);
    bool ReallocLastBlock(UByte* ptr, UInt32 oldSize, UInt32 newSize);
    void SetDefaultPageSize(UInt dps);
    UInt16 GetPageOffset(const UByte* trArg) const
    {
        GASSERT(trArg - (const UByte*)pLastPage >= 0 && trArg - (const UByte*)pLastPage < 65536);
        return (UInt16)(trArg - (const UByte*)pLastPage);
    }

    static UInt16 GetPageOffset(const void* pageArg, const UByte* trArg)
    {
        const Page* pVar = (const Page*)pageArg;
        GASSERT(trArg - (const UByte*)pVar >= 0 && trArg - (const UByte*)pVar < 65536);
        return (UInt16)(trArg - (const UByte*)pVar);
    }
    static const void* GetPagePtr(const UByte* initialPtrArg, UInt16 offtopageArg) { return initialPtrArg - offtopageArg; }
    static bool IsInPage(const void* pageArg, const UByte* trArg)
    {
        GASSERT(pageArg && trArg);
        const Page* pVar = (const Page*)pageArg;
        return (trArg - (const UByte*)(&pVar->PageSize + 1)) < (SInt)pVar->PageSize;
    }
    static const void* GetNextPage(const void* pageArg, const UByte** dataArg)
    {
        GASSERT(pageArg && dataArg);
        const Page* pVar = (const Page*)pageArg;
        pVar = pVar->pNext;
        if (pVar)
        *dataArg = pVar->GetBufferPtr();
        else
        *dataArg = NULL;
        return pVar;
    }
};

class GFxShapeCharacterDef;

class GFxPathData
{
    public:
    enum { Signature = 0x12345678 };

    struct PathsInfo
    {
        const UByte* pPaths;
        UInt PathsCount;
        UInt ShapesCount;
        UInt16 PathsPageOffset;

        PathsInfo():pPaths(NULL), PathsCount(0), ShapesCount(0), PathsPageOffset(0) {}
    };

    class PathsIterator;
    class EdgesIterator
    {
        friend class PathsIterator;
        const UByte* pPath;

        UInt EdgeIndex;
        UInt EdgesCount;
        SInt MoveX, MoveY;
        UInt CurEdgesInfo;
        UInt CurEdgesInfoMask;

        const SInt16* pVertices16;
        const SInt32* pVertices32;

        Float Sfactor;

        public:
        EdgesIterator():pPath(0), EdgesCount(0) {}
        EdgesIterator(const PathsIterator&);

        bool IsFinished() const { return EdgeIndex >= EdgesCount; }

        void GetMoveXY(Float* pxArg, Float* pyArg)
        {
            *pxArg = MoveX * Sfactor;
            *pyArg = MoveY * Sfactor;
        }

        struct Edge
        {
            Float Cx, Cy, Ax, Ay;
            bool Curve;
        };
        struct PlainEdge
        {
            SInt32 Data[4];
            UInt Size;
        };
        void GetEdge(Edge*, bool doLines2CurveConv = false);
        void GetPlainEdge(PlainEdge*);
        UInt GetEdgesCount() const { return EdgesCount; }
    };
    class PathsIterator
    {
        friend class EdgesIterator;
        friend class GFxShapeCharacterDef;
        friend class GFxShapeNoStylesDef;

        const GFxShapeNoStylesDef* pShapeDef;
        const UByte* CurPathsPtr;
        GFxPathData::PathsInfo Paths;
        UInt CurIndex;
        UInt Count;
        Float Sfactor;

        void SkipComplex();
        void CheckPage();

        PathsIterator(const GFxShapeCharacterDef* pdef);
        public:

        void AddForTessellation(GCompoundShape *cs);

        void Skip()
        {
            if (!IsFinished())
            {
                GASSERT(CurIndex < Count);
                if (IsNewShape())
                {
                    ++CurPathsPtr;
                }
                else
                SkipComplex();
                ++CurIndex;
                CheckPage();
            }
        }

        bool IsNewShape() const
        {
            GASSERT(CurPathsPtr);
            return ((*CurPathsPtr & (GFxPathConsts::PathTypeMask | GFxPathConsts::PathSizeMask)) == 0);
        }
        bool IsFinished() const { return CurIndex >= Count; }

        void GetStyles(UInt* pfill0, UInt* pfill1, UInt* pline) const;

        EdgesIterator GetEdgesIterator() const { return EdgesIterator(*this); }
        void AdvanceBy(const EdgesIterator& edgeIt);

        UInt GetEdgesCount() const { return EdgesIterator(*this).GetEdgesCount(); }
    };
};

class GFxSwfPathData
{
    public:
    enum { Signature = 0x07654321 };

    enum Flags
    {
        Flags_HasFillStyles = 0x1,
        Flags_HasLineStyles = 0x2,
        Flags_HasExtendedFillNum = 0x4,

        Mask_NumBytesInMemCnt = 0x18,
        Shift_NumBytesInMemCnt = 3,

        Mask_NumBytesInGeomCnt = 0x60,
        Shift_NumBytesInGeomCnt = 5
    };
    class PathsIterator;
    class EdgesIterator
    {
        friend class PathsIterator;
        PathsIterator* pPathIter;

        UInt EdgeIndex;

        UInt CalcEdgesCount();
        public:
        EdgesIterator(): pPathIter(NULL), EdgeIndex(0) {}
        EdgesIterator(PathsIterator&);

        bool IsFinished() const;

        void GetMoveXY(Float* px, Float* py);

        struct Edge
        {
            Float Cx, Cy, Ax, Ay;
            bool Curve;
        };
        struct PlainEdge
        {
            SInt32 Data[4];
            UInt Size;
        };
        void GetEdge(Edge*, bool doLines2CurveConv = false);
        void GetPlainEdge(PlainEdge*);
        UInt GetEdgesCount() const;
    };
    class PathsIterator
    {
        friend class GFxShapeCharacterDef;
        friend class GFxConstShapeNoStylesDef;
        friend class EdgesIterator;

        const GFxConstShapeNoStylesDef* pShapeDef;
        GFxStream Stream;
        UInt Fill0, Fill1, Line;
        enum RecordType
        {
            Rec_None = 0,
            Rec_EndOfShape = 1,
            Rec_NewShape = 2,
            Rec_NonEdge = 3,
            Rec_EdgeMask = 0x80,
            Rec_StraightEdge = 4 | Rec_EdgeMask,
            Rec_CurveEdge = 5 | Rec_EdgeMask
        };
        UByte Record;
        UInt PathsCount;
        UInt ShapesCount;
        SInt MoveX, MoveY;
        UInt FillBase;
        UInt LineBase;
        UInt CurFillStylesNum;
        UInt CurLineStylesNum;
        UInt NumFillBits;
        UInt NumLineBits;
        UInt CurEdgesCount;
        UInt CurPathsCount;
        UByte PathFlags;
        SInt Ax, Ay, Cx, Cy, Dx, Dy;
        Float Sfactor;

        void SkipComplex();
        void ReadNext();
        void ReadNextEdge();

        PathsIterator(const GFxShapeCharacterDef* pdef);
        public:
        PathsIterator(const PathsIterator& p);

        void AddForTessellation(GCompoundShape *cs);

        void Skip()
        {
            if (!IsFinished())
            {
                if (IsNewShape())
                {
                    ReadNextEdge();
                }
                else
                SkipComplex();
            }
        }

        bool IsNewShape() const
        {
            return Record == Rec_NewShape;
        }
        bool IsFinished() const { return Record == Rec_EndOfShape; }

        void GetStyles(UInt* fill0Arg, UInt* fill1Arg, UInt* lineArg) const
        {
            *fill0Arg = Fill0; *fill1Arg = Fill1; *lineArg = Line;
        }

        EdgesIterator GetEdgesIterator() { return EdgesIterator(*this); }
        void AdvanceBy(const EdgesIterator& ) {}

        UInt GetEdgesCount() const;
    };

    static UInt GetMemorySize(const UByte* p);
    static void GetShapeAndPathCounts(const UByte* p, UInt* pshapesCnt, UInt* ppathsCnt);
};

class GFxPathPacker
{
    public:
    GFxPathPacker();

    void Pack(GFxPathAllocator* pallocator, GFxPathData::PathsInfo* ppathsInfo);
    void SetFill0(UInt fill0Arg) { Fill0 = fill0Arg; }
    void SetFill1(UInt fill1Arg) { Fill1 = fill1Arg; }
    void SetLine (UInt lineArg) { Line = lineArg; }

    UInt GetFill0() const { return Fill0; }
    UInt GetFill1() const { return Fill1; }
    UInt GetLine () const { return Line; }

    void SetMoveTo(SInt x, SInt y, UInt numBits = 0);
    void SetMoveToLastVertex() { SetMoveTo(Ex, Ey); }
    void AddLineTo(SInt x, SInt y, UInt numBits = 0);
    void AddCurve (SInt cx, SInt cy, SInt ax, SInt ay, UInt numBits = 0);
    void LineToAbs(SInt x, SInt y);
    void CurveToAbs(SInt cx, SInt cy, SInt ax, SInt ay);
    void ClosePath();
    void GetLastVertex(SInt* xArg, SInt *yArg) const { *xArg = Ex; *yArg = Ey; }

    void Reset();
    void ResetEdges() { EdgesIndex = LinesNum = CurvesNum = 0; NewShape = 0; }
    bool IsEmpty() const { return EdgesIndex == 0; }
    void SetNewShape() { NewShape = 1; }

    protected:

    UInt Fill0, Fill1, Line;

    SInt Ax, Ay;
    SInt Ex, Ey;

    struct Edge
    {

        SInt Cx, Cy;
        SInt Ax, Ay;
        enum
        {
            Curve,
            Line
        };
        UByte Type;

        Edge() { Cx = Cy = Ax = Ay = 0; Type = Line; }
        Edge(SInt xArg, SInt yArg): Cx(xArg), Cy(yArg), Ax(xArg), Ay(yArg), Type(Line) {}
        Edge(SInt cxArg, SInt cyArg, SInt axArg, SInt ayArg): Cx(cxArg), Cy(cyArg), Ax(axArg), Ay(ayArg), Type(Curve) {}

        bool IsLine() { return Type == Line; }
        bool IsCurve() { return Type == Curve; }
    };
    GTL::garray<Edge> Edges;
    UInt EdgesIndex;
    UInt CurvesNum;
    UInt LinesNum;
    UByte EdgesNumBits;
    bool NewShape;

};

// The exe's RTTI: GFxShapeCharacterDef : GFxShapeBaseCharacterDef : GFxCharacterDef (GFxMorphCharacterDef derives from it).
class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef
{

    public:
    typedef GTL::garray<GFxMeshSet*> MeshSetPtrArray;
    enum
    {
        Flags_TexturedFill = 1,
        Flags_Sfactor20 = 2,
        Flags_LocallyAllocated = 4,
        Flags_NonZeroFill = 8,
        Flags_ValidBounds = 0x10,
        Flags_ValidHitResult = 0x20,

        Flags_StylesSupport = 0x40,
        Flags_S9GSupport = 0x80
    };
    enum PathDataFormatType
    {
        PathData_Swf,
        PathData_PathPacker
    };

    GFxShapeCharacterDef();
    virtual ~GFxShapeCharacterDef();

    void ResetCache();
    static void ResetS9GCache(MeshSetPtrArray*&);

    virtual void Display(GFxDisplayContext &context, GFxCharacter* inst, StackData stackdata);
    void Display(GFxDisplayParams &params,
    bool edgeAADisabled,
    GFxCharacter* inst);

    virtual GRectF GetBoundsLocal() const;

    virtual GRectF GetRectBoundsLocal() const { return GFxShapeCharacterDef::GetBoundsLocal(); }
    virtual void SetRectBoundsLocal(const GRectF&) {}

    bool PointInShape(const GCompoundShape& shape, Float x, Float y) const;

    int GetTexture9GridStyle(const GCompoundShape& cs) const;

    void AddShapeToMesh(GFxMeshSet *meshSet, GCompoundShape* cs,
    GFxDisplayContext &context,
    GFxScale9GridInfo* s9g) const;

    const GRectF& GetBound() const { return Bound; }

    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const = 0;

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g) const = 0;

    virtual void PreTessellate(Float masterScale, const GFxRenderConfig& config) = 0;

    virtual void ComputeBound(GRectF* r) const = 0;

    virtual void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const = 0;

    virtual UInt32 ComputeGeometryHash() const = 0;
    virtual bool IsEqualGeometry(const GFxShapeCharacterDef& cmpWith) const = 0;

    virtual MeshSetPtrArray* GetCachedMeshesS9G() { return NULL; }

    virtual const GFxFillStyle* GetFillStyles(UInt* pstylesNum) const;
    virtual const GFxLineStyle* GetLineStyles(UInt* pstylesNum) const;
    virtual void GetFillAndLineStyles(const GFxFillStyle**, UInt* pfillStylesNum,
    const GFxLineStyle**, UInt* plineStylesNum) const;
    virtual void GetFillAndLineStyles(GFxDisplayParams*) const;

    void SetBound(const GRectF& rArg) { Bound = rArg; }
    void SetValidBoundsFlag(bool flagArg) { (flagArg) ? Flags |= Flags_ValidBounds : Flags &= ~Flags_ValidBounds; }
    bool HasValidBounds() const { return (Flags & Flags_ValidBounds) != 0; }

    void SetNonZeroFill(bool flagArg)
    {
        if (flagArg) Flags |= Flags_NonZeroFill; else Flags &= ~Flags_NonZeroFill;
    }
    bool IsNonZeroFill() const { return (Flags & Flags_NonZeroFill) != 0; }

    bool HasTexturedFill() const { return Flags & Flags_TexturedFill; }

    static void ApplyScale9Grid(GCompoundShape* shape, const GFxScale9GridInfo& sg);

    virtual UInt GetResourceTypeCode() const { return MakeTypeCode(RT_ShapeDef); }

    void SetHintedGlyphSize(UInt sArg) { HintedGlyphSize = UByte(sArg); }
    UInt GetHintedGlyphSize() const { return HintedGlyphSize; }

    virtual const UByte* GetPathData() const = 0;
    virtual UInt GetPathDataType() const = 0;
    virtual void GetShapeAndPathCounts(UInt* pshapesCnt, UInt* ppathsCnt) const = 0;
    UInt GetFlags() const { return Flags; }
    public:

    class PathsIterator : public GRefCountBase<PathsIterator>
    {
        public:
        struct StateInfo
        {
            enum StateT
            {
                St_Setup,
                St_NewShape,
                St_NewPath,
                St_Edge,
                St_Finished
            } State;
            union
            {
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
        virtual bool GetNext(StateInfo* pcontext) = 0;
    };
    virtual PathsIterator* GetPathsIterator() const = 0;
    protected:
    template<class PathData>
    bool DefPointTestLocalImpl(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    template<class PathData>
    void TessellateImpl(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g,
    Float maxStrokeExtent = 100.f) const;

    template<class PathData>
    void PreTessellateImpl(Float masterScale,
    const GFxRenderConfig& config,
    Float maxStrokeExtent = 100.f);

    template<class PathData>
    void ComputeBoundImpl(GRectF* r) const;

    template<class PathData>
    void MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const;

    template<class PathData>
    UInt32 ComputeGeometryHashImpl() const;

    template<class PathData>
    bool IsEqualGeometryImpl(const GFxShapeCharacterDef& cmpWith) const;

    void SetValidHitResultFlag(bool vArg = true) const { (vArg) ? Flags |= Flags_ValidHitResult : Flags &= ~Flags_ValidHitResult; }
    bool HasValidHitResult() const { return (Flags & Flags_ValidHitResult) != 0; }

    virtual void SetMaxStrokeExtent(Float) {}
    virtual Float GetMaxStrokeExtent() const { return 100.f; }
    protected:

    GRectF Bound;
    int PreTessellatedScaleKey;

    GPodVectorAdaptiveBounds<GFxMeshSet*> CachedMeshes;

    mutable UByte Flags;

    UByte HintedGlyphSize;

};

class GFxConstShapeNoStylesDef : public GFxShapeCharacterDef
{
    public:
    GFxConstShapeNoStylesDef() : pPaths(NULL) {}

    void Read(GFxLoadProcess* p, GFxTagType tagType, UInt lenInBytes, bool withStyle);

    virtual void ComputeBound(GRectF* r) const;
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    virtual void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const;

    virtual UInt32 ComputeGeometryHash() const;
    virtual bool IsEqualGeometry(const GFxShapeCharacterDef& cmpWith) const;

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g) const;
    virtual void PreTessellate(Float masterScale, const GFxRenderConfig& config);

    virtual PathsIterator* GetPathsIterator() const;

    GFxSwfPathData::PathsIterator GetNativePathsIterator() const
    {
        return GFxSwfPathData::PathsIterator::PathsIterator(this);
    }

    virtual const UByte* GetPathData() const { return pPaths; }
    virtual UInt GetPathDataType() const { return PathData_Swf; }
    const UByte* GetNativePathData() const { return pPaths; }
    virtual void GetShapeAndPathCounts(UInt* pshapesCnt, UInt* ppathsCnt) const;
    protected:
    void Read(GFxLoadProcess* p, GFxTagType tagType, UInt lenInBytes, bool withStyle,
    GFxFillStyleArray*, GFxLineStyleArray*);
    protected:
    UByte* pPaths;
};

class GFxShapeNoStylesDef : public GFxShapeCharacterDef
{
    public:
    GFxShapeNoStylesDef(UInt pageSize = GFxPathAllocator::Default_PageBufferSize);

    virtual void ComputeBound(GRectF* r) const;
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    virtual void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const;

    virtual UInt32 ComputeGeometryHash() const;
    virtual bool IsEqualGeometry(const GFxShapeCharacterDef& cmpWith) const;

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g) const;
    virtual void PreTessellate(Float masterScale, const GFxRenderConfig& config);

    void StartNewShape()
    {
        GFxPathPacker pVar;
        pVar.SetNewShape();
        pVar.Pack(&PathAllocator, &Paths);
        SetValidHitResultFlag(false);
    }

    void AddPath(GFxPathPacker* athArg)
    {
        if (!athArg->IsEmpty())
        {
            athArg->Pack(&PathAllocator, &Paths);
            SetValidHitResultFlag(false);
        }
    }

    GFxPathData::PathsIterator GetNativePathsIterator() const
    {
        return GFxPathData::PathsIterator::PathsIterator(this);
    }

    virtual PathsIterator* GetPathsIterator() const;

    virtual const UByte* GetPathData() const { return (const UByte*)&Paths; }
    virtual UInt GetPathDataType() const { return PathData_PathPacker; }
    const GFxPathData::PathsInfo* GetNativePathData() const { return &Paths; }
    virtual void GetShapeAndPathCounts(UInt* pshapesCnt, UInt* ppathsCnt) const;
    protected:
    GFxPathAllocator PathAllocator;
    GFxPathData::PathsInfo Paths;
};

class GFxConstShapeWithStylesDef : public GFxConstShapeNoStylesDef
{
    public:
    GFxConstShapeWithStylesDef();
    ~GFxConstShapeWithStylesDef();

    void Read(GFxLoadProcess* p, GFxTagType tagType, UInt lenInBytes, bool withStyle);

    virtual GRectF GetRectBoundsLocal() const { return RectBound; }
    virtual void SetRectBoundsLocal(const GRectF& rArg) { RectBound = rArg; }

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g) const;

    virtual void PreTessellate(Float masterScale, const GFxRenderConfig& config);
    virtual const GFxFillStyle* GetFillStyles(UInt* stylesNumArg) const
    {
        *stylesNumArg = FillStylesNum;
        return pFillStyles;
    }
    virtual const GFxLineStyle* GetLineStyles(UInt* stylesNumArg) const
    {
        *stylesNumArg = LineStylesNum;
        return pLineStyles;
    }
    virtual void GetFillAndLineStyles(const GFxFillStyle** pfillStylesArg, UInt* fillStylesNumArg,
    const GFxLineStyle** plineStylesArg, UInt* lineStylesNumArg) const
    {
        *pfillStylesArg = pFillStyles;
        *fillStylesNumArg = FillStylesNum;
        *plineStylesArg = pLineStyles;
        *lineStylesNumArg = LineStylesNum;
    }
    virtual void GetFillAndLineStyles(GFxDisplayParams* paramsArg) const
    {
        paramsArg->pFillStyles = pFillStyles;
        paramsArg->pLineStyles = pLineStyles;
        paramsArg->FillStylesNum = FillStylesNum;
        paramsArg->LineStylesNum = LineStylesNum;
    }
    virtual MeshSetPtrArray* GetCachedMeshesS9G();

    bool IsEmpty() const
    {
        return FillStylesNum == 0 && LineStylesNum == 0;
    }

    protected:

    virtual void SetMaxStrokeExtent(Float mArg) { MaxStrokeExtent = mArg; }
    virtual Float GetMaxStrokeExtent() const { return MaxStrokeExtent; }
    protected:
    MeshSetPtrArray* pCachedMeshesS9g;
    const GFxFillStyle* pFillStyles;
    const GFxLineStyle* pLineStyles;
    UInt32 FillStylesNum;
    UInt32 LineStylesNum;
    Float MaxStrokeExtent;
    GRectF RectBound;
};

class GFxShapeWithStylesDef : public GFxShapeNoStylesDef
{
    public:
    GFxShapeWithStylesDef(UInt pageSize = GFxPathAllocator::Default_PageBufferSize);
    ~GFxShapeWithStylesDef();

    virtual GRectF GetRectBoundsLocal() const { return RectBound; }
    virtual void SetRectBoundsLocal(const GRectF& rArg) { RectBound = rArg; }

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &renderInfo,
    GFxScale9GridInfo* s9g) const;

    virtual void PreTessellate(Float masterScale, const GFxRenderConfig& config);

    virtual const GFxFillStyle* GetFillStyles(UInt* stylesNumArg) const
    {
        *stylesNumArg = (UInt)FillStyles.size();
        return ((UInt)FillStyles.size() > 0) ? &FillStyles[0] : NULL;
    }
    virtual const GFxLineStyle* GetLineStyles(UInt* stylesNumArg) const
    {
        *stylesNumArg = (UInt)LineStyles.size();
        return ((UInt)LineStyles.size() > 0) ? &LineStyles[0] : NULL;
    }
    virtual void GetFillAndLineStyles(const GFxFillStyle** pfillStylesArg, UInt* fillStylesNumArg,
    const GFxLineStyle** plineStylesArg, UInt* lineStylesNumArg) const
    {
        *fillStylesNumArg = (UInt)FillStyles.size();
        *lineStylesNumArg = (UInt)LineStyles.size();
        *pfillStylesArg = ((UInt)FillStyles.size() > 0) ? &FillStyles[0] : NULL;
        *plineStylesArg = ((UInt)LineStyles.size() > 0) ? &LineStyles[0] : NULL;
    }
    virtual void GetFillAndLineStyles(GFxDisplayParams* paramsArg) const
    {
        paramsArg->FillStylesNum = (UInt)FillStyles.size();
        paramsArg->LineStylesNum = (UInt)LineStyles.size();
        paramsArg->pFillStyles = (paramsArg->FillStylesNum > 0) ? &FillStyles[0] : NULL;
        paramsArg->pLineStyles = (paramsArg->LineStylesNum > 0) ? &LineStyles[0] : NULL;
    }

    virtual MeshSetPtrArray* GetCachedMeshesS9G();

    void SetToImage(GFxImageResource *pimage, bool bilinear);

    UInt AddFillStyle(const GFxFillStyle& styleArg)
    {
        SetValidHitResultFlag(false);
        FillStyles.push_back(styleArg);
        return (UInt)FillStyles.size();
    }

    UInt GetNumFillStyles() const { return (UInt)FillStyles.size(); }
    const GFxFillStyle& GetLastFillStyle() const { return FillStyles[FillStyles.size() - 1]; }
    GFxFillStyle& GetLastFillStyle() { return FillStyles[FillStyles.size() - 1]; }

    UInt AddLineStyle(const GFxLineStyle& styleArg)
    {
        SetValidHitResultFlag(false);
        LineStyles.push_back(styleArg);
        return (UInt)LineStyles.size();
    }

    UInt GetNumLineStyles() const { return (UInt)LineStyles.size(); }
    const GFxLineStyle& GetLastLineStyle() const { return LineStyles[LineStyles.size() - 1]; }
    GFxLineStyle& GetLastLineStyle() { return LineStyles[LineStyles.size() - 1]; }

    bool IsEmpty() const
    {
        return FillStyles.size() == 0 && LineStyles.size() == 0;
    }

    protected:

    virtual void SetMaxStrokeExtent(Float mArg) { MaxStrokeExtent = mArg; }
    virtual Float GetMaxStrokeExtent() const { return MaxStrokeExtent; }
    protected:
    MeshSetPtrArray* pCachedMeshesS9g;
    GFxPathAllocator PathAllocator;
    GFxFillStyleArray FillStyles;
    GFxLineStyleArray LineStyles;
    Float MaxStrokeExtent;
    GRectF RectBound;
};

#endif
