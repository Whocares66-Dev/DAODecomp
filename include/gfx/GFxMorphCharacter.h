#ifndef INC_GFXMORPHCHARACTER_H
#define INC_GFXMORPHCHARACTER_H

#include "GFxShape.h"

class GFxMorphCharacterDef;

class GFxMorphCharacterDef : public GFxShapeWithStylesDef
{
    public:
    GFxMorphCharacterDef();
    virtual ~GFxMorphCharacterDef();

    void Read(GFxLoadProcess* p, const GFxTagInfo& tagInfo, bool withStyle);

    virtual void Display(GFxDisplayContext &context, GFxCharacter* inst, StackData stackData);

    void LerpMatrix(GRenderer::Matrix& t, const GRenderer::Matrix& m1,
    const GRenderer::Matrix& m2, const Float ratio);

    virtual void Tessellate(GFxMeshSet *p, Float tolerance,
    GFxDisplayContext &context,
    GFxScale9GridInfo* s9g) const;
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0,
    const GFxCharacter *pinst = 0) const;
    virtual GRectF GetRectBoundsLocal() const { GRectF rVar; ComputeBound(&rVar); return rVar; }

    void ComputeBound(GRectF* r) const;
    void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const;

    private:
    GFxConstShapeNoStylesDef* pShape1;
    GFxConstShapeNoStylesDef* pShape2;
    GFxFillStyleArray Shape1FillStyles;
    GFxFillStyleArray Shape2FillStyles;
    GFxLineStyleArray Shape1LineStyles;
    GFxLineStyleArray Shape2LineStyles;

    void ReadMorphFillStyle(GFxLoadProcess* p, GFxTagType tagType, GFxFillStyle& fs1, GFxFillStyle& fs2);

    class Edge
    {
        public:
        Edge();
        Edge(Float cx, Float cy, Float ax, Float ay);
        void AddForTessellation(GCompoundShape *pcompoundShape) const;

        Float Cx, Cy;
        Float Ax, Ay;
    };

    class Path
    {
        public:
        Path();
        Path(Float ax, Float ay, UInt fill0, UInt fill1, UInt line);

        void Reset(Float ax, Float ay, UInt fill0, UInt fill1, UInt line);
        bool IsEmpty() const;

        void AddForTessellation(GCompoundShape *pcompoundShape) const;

        UInt Fill0, Fill1, Line;
        Float Ax, Ay;
        GTL::garray<Edge> Edges;
        bool NewShape;
    };
    GTL::garray<Path> Paths;

    Float LastRatio;
    GFxMeshSet* pMesh;
};

#endif
