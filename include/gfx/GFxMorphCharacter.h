#ifndef INC_GFXMORPHCHARACTER_H
#define INC_GFXMORPHCHARACTER_H

#include "GFxShapeCharacterDef.h"
class GCompoundShape;

class GFxMorphCharacterDef;

// Exe: RTTI vftable 0x00B4CC2C, 22 slots: GFxShapeCharacterDef's 21 with its
// own destructor (0x0095DD50), Display (3, 0x0095BBB0), DefPointTestLocal (4,
// 0x0095C3E0), GetRectBoundsLocal (6, 0x0095DC60), slots 11 (0x0095C640) and 12
// (0x0095BB60), and one new slot 21 (0x0095CF80). The two ConstShapeNoStyles
// shapes are held in the members below.
class GFxMorphCharacterDef : public GFxShapeCharacterDef
{
  public:
    GFxMorphCharacterDef();
    virtual ~GFxMorphCharacterDef();

    void Read(GFxLoadProcess *p, const GFxTagInfo &tagInfo, bool withStyle);

    virtual void Display(GFxDisplayContext &context,
                         GFxCharacter *inst); // 0x0095BBB0
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;
    virtual GRectF GetRectBoundsLocal() const;
    virtual void vf11_00948CD0(GRectF *out) const;       // 0x0095C640
    virtual void vf12_0094C4A0(GCompoundShape * value, Float amount); // 0x0095BB60
    virtual void vf21_0095CF80(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &context,
                               GFxScale9GridInfo *s9g); // 0x0095CF80

    void LerpMatrix(GRenderer::Matrix &t, const GRenderer::Matrix &m1, const GRenderer::Matrix &m2, const Float ratio);

    void MakeCompoundShape(GCompoundShape *cs, Float tolerance) const;

  private:
    GFxConstShapeNoStyles *pShape1;
    GFxConstShapeNoStyles *pShape2;
    GFxFillStyleArray Shape1FillStyles;
    GFxFillStyleArray Shape2FillStyles;
    GFxLineStyleArray Shape1LineStyles;
    GFxLineStyleArray Shape2LineStyles;

    void ReadMorphFillStyle(GFxLoadProcess *p, GFxTagType tagType, GFxFillStyle &fs1, GFxFillStyle &fs2);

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
    GFxMeshSet *pMesh;
};

#endif
