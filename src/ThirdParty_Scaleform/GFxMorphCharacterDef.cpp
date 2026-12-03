// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacterDef.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxMesh.h"
#include "gfx/GMath.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"

// FUNCTION: 0x0095BB60
void GFxMorphCharacterDef::vf12_0094C4A0(int value, Float amount)
{
    GCompoundShape *compound = reinterpret_cast<GCompoundShape *>(value);
    compound->RemoveAll();
    compound->SetCurveTolerance(amount);
    const UPInt count = Paths.size();
    for (UPInt i = 0; i < count; ++i)
        Paths[i].AddForTessellation(compound);
}

// FUNCTION: 0x0095BBB0
void GFxMorphCharacterDef::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    Float ratio = inst->GetRatio();

    // Lerp bounds
    GRectF r;
    r.SetLerp(pShape1->Bound, pShape2->Bound, ratio);
    shape.Bound = r;
    shape.Flags2C |= 0x10;

    // Lerp fill styles
    if (ratio != LastRatio)
    {
        for (UPInt i = 0, n = shape.FillStyles.size(); i < n; ++i)
        {
            GFxFillStyle &fs = shape.FillStyles[i];
            const GFxFillStyle &fs1 = Shape1FillStyles[i];
            const GFxFillStyle &fs2 = Shape2FillStyles[i];
            fs.SetLerp(fs1, fs2, ratio);
        }
    }

    // Lerp line styles
    if (ratio != LastRatio)
    {
        for (UPInt i = 0, n = shape.LineStyles.size(); i < n; ++i)
        {
            GFxLineStyle &ls = shape.LineStyles[i];
            const GFxLineStyle &ls1 = Shape1LineStyles[i];
            const GFxLineStyle &ls2 = Shape2LineStyles[i];
            ls.StyleFlags = ls1.StyleFlags;
            ls.Width = (UInt16)gfrnd(gflerp((Float)ls1.GetWidth(), (Float)ls2.GetWidth(), ratio));
            ls.Color = GColor::Blend(ls1.Color, ls2.Color, ratio);
            if (ls1.HasComplexFill())
            {
                const GFxFillStyle *pcf1 = ls1.GetComplexFill();
                const GFxFillStyle *pcf2 = ls2.GetComplexFill();
                if (ls.pComplexFill)
                    ls.pComplexFill->SetLerp(*pcf1, *pcf2, ratio);
                else
                {
                    GFxFillStyle *pcf = new GFxFillStyle();
                    pcf->SetLerp(*pcf1, *pcf2, ratio);
                    ls.pComplexFill = pcf;
                }
            }
        }
    }

    // Lerp paths
    Float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    UInt edgesCount1 = 0, edgesCount2 = 0;
    UInt fill0 = 0, fill1 = 0, line = 0;
    GFxSwfPathData::PathsIterator piter1 = pShape1->GetNativePathsIterator();
    GFxSwfPathData::PathsIterator piter2 = pShape2->GetNativePathsIterator();
    GFxSwfPathData::EdgesIterator eiter1, eiter2;
    UPInt pathIdx = 0;

    while (!piter1.IsFinished() || !piter2.IsFinished())
    {
        if (edgesCount1 == 0)
        {
            eiter1 = piter1.GetEdgesIterator();
            edgesCount1 = eiter1.GetEdgesCount();
            eiter1.GetMoveXY(&x1, &y1);
            piter1.GetStyles(&fill0, &fill1, &line);
        }
        if (edgesCount2 == 0)
        {
            eiter2 = piter2.GetEdgesIterator();
            edgesCount2 = eiter2.GetEdgesCount();
            eiter2.GetMoveXY(&x2, &y2);
        }

        Path &path = Paths[pathIdx];
        path.Fill0 = fill0;
        path.Fill1 = fill1;
        path.Line = line;
        path.Ax = gflerp(x1, x2, ratio);
        path.Ay = gflerp(y1, y2, ratio);

        for (UPInt i = 0, n = path.Edges.size(); i < n; ++i)
        {
            GFxSwfPathData::EdgesIterator::Edge e1, e2;
            if (!eiter1.IsFinished())
            {
                eiter1.GetEdge(&e1, true);
                if (!eiter2.IsFinished())
                    eiter2.GetEdge(&e2, true);
                else
                    e2 = e1;
            }
            else if (!eiter2.IsFinished())
            {
                eiter2.GetEdge(&e2, true);
                e1 = e2;
            }
            else
            {
                e1.Cx = e1.Cy = e1.Ax = e1.Ay = 0;
                e1.Curve = false;
                e2 = e1;
            }
            Edge &dst = path.Edges[i];
            dst.Cx = gflerp(e1.Cx, e2.Cx, ratio);
            dst.Cy = gflerp(e1.Cy, e2.Cy, ratio);
            dst.Ax = gflerp(e1.Ax, e2.Ax, ratio);
            dst.Ay = gflerp(e1.Ay, e2.Ay, ratio);
        }

        ++pathIdx;
        if (edgesCount1 == edgesCount2)
        {
            edgesCount1 = 0;
            edgesCount2 = 0;
        }
        else if (edgesCount1 < edgesCount2)
        {
            edgesCount2 -= edgesCount1;
            edgesCount1 = 0;
        }
        else
        {
            edgesCount1 -= edgesCount2;
            edgesCount2 = 0;
        }
    }

    GRenderer::Matrix mat;
    GRenderer::Cxform cx;
    inst->GetWorldMatrix(&mat);
    inst->GetWorldCxform(&cx);
    Float pixelScale = context.GetPixelScale();
    Float screenPixelSize = (Float)(20.0 / mat.GetMaxScale() / pixelScale);
    GPtr<GFxScale9GridInfo> s9g;
    if (inst->DoesScale9GridExist())
        s9g = *inst->GetScale9GridInfo(context.GetPixelScale());

    GFxMeshSet *pmesh = pMesh;
    const GFxRenderConfig &rconfig = *context.GetRenderConfig();
    bool rebuild = (pmesh == 0);
    bool edgeAADisabled = (inst->GetClipDepth() > 0);
    bool useEdgeAA = rconfig.IsUsingEdgeAA() && (rconfig.IsEdgeAATextured() || !(shape.Flags2C & 1)) &&
                     !edgeAADisabled && context.MaskRenderCount == 0;
    if (pmesh && pmesh->IsUsingEdgeAA() != useEdgeAA)
        rebuild = true;

    Float s9gKey[GFxScale9GridInfo::KeySize];
    if (s9g)
    {
        s9g->MakeKey(s9gKey);
        if (!pmesh || !pmesh->Scale9GridFits(s9gKey))
            rebuild = true;
    }

    if (ratio != LastRatio || rebuild)
    {
        delete pMesh;
        LastRatio = ratio;
        pMesh = new GFxMeshSet(screenPixelSize, Float(screenPixelSize * 0.75), (inst->GetClipDepth() > 0), true);
        vf21_0095CF80(pMesh, pMesh->GetCurveError(), context, s9g);
        if (s9g)
            pMesh->SetScale9GridKey(s9gKey, 0);
    }

    GFxDisplayParams params(context, mat, cx, inst->GetActiveBlendMode(), shape.FillStyles, shape.LineStyles);
    pMesh->Display(params, s9g.GetPtr() != NULL);
}

// Tests the point against the interpolated shape: bounds first, then the even-odd test of the tessellated paths.
// FUNCTION: 0x0095C3E0
bool GFxMorphCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    GPtr<GFxScale9GridInfo> s9g;
    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = *pinst->GetScale9GridInfo(1.0f);
        if (s9g)
            s9g->Compute();
    }

    GRectF bounds = shape.Bound;
    if (!(shape.Flags2C & 0x10))
        shape.ComputeBound(&bounds);
    if (s9g)
        bounds = s9g->AdjustBounds(bounds);
    if (!bounds.Contains(pt))
        return false;
    if (!testShape)
        return true;

    GCompoundShape cs;
    cs.SetCurveTolerance(10.0f);
    for (UPInt i = 0; i < Paths.size(); ++i)
    {
        if (Paths[i].NewShape)
        {
            if (s9g)
                ApplyScale9Grid(&cs, *s9g);
            if (cs.PointInShape(pt.x, pt.y, false))
                return true;
            cs.RemoveAll();
        }
        else
            Paths[i].AddForTessellation(&cs);
    }
    if (s9g)
        ApplyScale9Grid(&cs, *s9g);
    return cs.PointInShape(pt.x, pt.y, false);
}

// Builds the mesh set's geometry from the morph's current paths.
// NONMATCHING: 2 bytes differ; the path flag test and the lea use [eax+ebx] where the exe has [ebx+eax] (same address)
// FUNCTION: 0x0095CF80
void GFxMorphCharacterDef::vf21_0095CF80(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &context,
                                         GFxScale9GridInfo *s9g)
{
    GCompoundShape cs;
    cs.SetCurveTolerance(tolerance);
    cs.SetNonZeroFill((shape.Flags2C >> 3) & 1);
    if (shape.Flags2C & 0x10)
        mesh->SetShapeBounds(shape.Bound, shape.vf15_00948960());
    if (s9g)
    {
        s9g->Compute();
        if (shape.Flags2C & 0x10)
            mesh->SetShapeBounds(s9g->AdjustBounds(shape.Bound), shape.vf15_00948960());
    }
    for (UPInt i = 0, n = Paths.size(); i < n; ++i)
    {
        if (Paths[i].NewShape)
        {
            shape.FUN_009489C0(mesh, &cs, context, s9g);
            cs.RemoveAll();
        }
        else
            Paths[i].AddForTessellation(&cs);
    }
    shape.FUN_009489C0(mesh, &cs, context, s9g);
    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        mesh->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }
}

// FUNCTION: 0x0095C640
void GFxMorphCharacterDef::vf11_00948CD0(GRectF *bounds) const
{
    bounds->SetRect(1e10f, 1e10f, -1e10f, -1e10f);
    for (UPInt i = 0, count = Paths.size(); i < count; ++i)
    {
        const Path &path = Paths[i];
        Float x = path.Ax, y = path.Ay;
        bounds->ExpandToPoint(x, y);
        for (UPInt j = 0, edgeCount = path.Edges.size(); j < edgeCount; ++j)
        {
            const Edge &edge = path.Edges[j];
            Float t = GMath2D::CalcQuadCurveExtremum(x, edge.Cx, edge.Ax);
            if (t > 0.0f && t < 1.0f)
            {
                Float px, py;
                GMath2D::CalcPointOnQuadCurve(x, y, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &px, &py);
                bounds->ExpandToPoint(px, py);
            }
            t = GMath2D::CalcQuadCurveExtremum(y, edge.Cy, edge.Ay);
            if (t > 0.0f && t < 1.0f)
            {
                Float px, py;
                GMath2D::CalcPointOnQuadCurve(x, y, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &px, &py);
                bounds->ExpandToPoint(px, py);
            }
            bounds->ExpandToPoint(edge.Ax, edge.Ay);
            x = edge.Ax;
            y = edge.Ay;
        }
    }
}

// FUNCTION: 0x0095CB70
void GFxMorphCharacterDef::ReadMorphFillStyle(GFxLoadProcess *load, GFxTagType tagType, GFxFillStyle &start,
                                              GFxFillStyle &end)
{
    GFxStream *stream = load->GetStream();
    UByte type = stream->ReadU8();
    start.Type = type;
    end.Type = type;
    stream->LogParse("morph fill style type = 0x%X\n", start.Type);
    if (start.Type == GFxFill_Solid)
    {
        struct ColorPair
        {
            GColor start;
            GColor end;
        } colors;
        stream->ReadRgba(&colors.start);
        stream->ReadRgba(&colors.end);
        start.RawColor = colors.start.Raw;
        end.RawColor = colors.end.Raw;
        stream->LogParse("morph fill style begin color: ");
        stream->LogParseClass(colors.start);
        stream->LogParse("morph fill style end color: ");
        stream->LogParseClass(colors.end);
        return;
    }

    if (start.Type & GFxFill_Gradient_TestBit)
    {
        stream->ReadMatrix(&start.ImageMatrix);
        stream->ReadMatrix(&end.ImageMatrix);
        UByte count = stream->ReadU8();
        struct
        {
            UInt reserved;
            bool linearRGB;
        } flags;
        flags.linearRGB = false;
        if (tagType == GFxTag_DefineShapeMorph2 || start.Type == GFxFill_FocalPointGradient)
        {
            if (count & 0x10)
                flags.linearRGB = true;
            count &= 15;
        }

        start.pGradientData = new GFxGradientData(GFxFillType(start.Type), count, flags.linearRGB);
        end.pGradientData = new GFxGradientData(GFxFillType(end.Type), count, flags.linearRGB);
        if (!start.pGradientData || !end.pGradientData)
        {
            start.Type = GFxFill_Solid;
            end.Type = GFxFill_Solid;
            return;
        }

        for (UInt i = 0; i < count; ++i)
        {
            (*start.pGradientData)[i].Read(load, tagType);
            (*end.pGradientData)[i].Read(load, tagType);
        }
        stream->LogParse("morph fsr: numGradients = %d\n", UInt(count));
        if (start.Type == GFxFill_FocalPointGradient)
        {
            start.pGradientData->SetFocalRatio((Float)(SInt16)stream->ReadU16() * 0.00390625);
            end.pGradientData->SetFocalRatio((Float)(SInt16)stream->ReadU16() * 0.00390625);
        }
    }
    else if (start.Type & GFxFill_Image_TestBit)
    {
        UInt id = stream->ReadU16();
        stream->LogParse("morph fsr BitmapChar = %d\n", id);
        load->GetResourceHandle(&start.pImage, GFxResourceId(id));
        end.pImage = start.pImage;
        stream->ReadMatrix(&start.ImageMatrix);
        stream->ReadMatrix(&end.ImageMatrix);
    }
}

// Reads the two endpoint shapes and partitions their edges into corresponding morph paths.
// FUNCTION: 0x0095D310
void GFxMorphCharacterDef::Read(GFxLoadProcess *load, const GFxTagInfo &tag, bool withStyle)
{
    GUNUSED(withStyle);

    GFxFillStyleArray &endFills = Shape2FillStyles;
    GFxLineStyleArray &startLines = Shape1LineStyles;
    GFxStream *stream = load->GetStream();

    GRectF bound1, bound2;
    GRectF rbound1, rbound2;
    stream->ReadRect(&bound1);
    stream->ReadRect(&bound2);

    if (tag.TagType == GFxTag_DefineShapeMorph2)
    {
        stream->ReadRect(&rbound1);
        stream->ReadRect(&rbound2);

        stream->ReadU8();
    }
    else
    {
        rbound1 = bound1;
        rbound2 = bound2;
    }

    pShape1->Bound = bound1;
    pShape2->Bound = bound2;
    pShape1->SetRectBoundsLocal(rbound1);
    pShape2->SetRectBoundsLocal(rbound2);

    UInt endShapeOffset = stream->ReadU32();
    int endShapeBase = stream->Tell();

    UInt fillStyleCount = stream->ReadVariableCount();

    UInt i;
    for (i = 0; i < fillStyleCount; i++)
    {
        GFxFillStyle fs1, fs2;

        ReadMorphFillStyle(load, tag.TagType, fs1, fs2);

        Shape1FillStyles.push_back(fs1);
        endFills.push_back(fs2);
    }

    UInt lineStyleCount = stream->ReadVariableCount();
    for (i = 0; i < lineStyleCount; i++)
    {
        startLines.resize(Shape1LineStyles.size() + 1);
        Shape2LineStyles.resize(Shape2LineStyles.size() + 1);
        GFxLineStyle &ls1 = Shape1LineStyles[Shape1LineStyles.size() - 1];
        GFxLineStyle &ls2 = Shape2LineStyles[Shape2LineStyles.size() - 1];

        ls1.Width = stream->ReadU16();
        ls2.Width = stream->ReadU16();

        if (tag.TagType == GFxTag_DefineShapeMorph2)
        {
            ls1.StyleFlags = ls2.StyleFlags = stream->ReadU16();

            if (ls1.StyleFlags & GFxLineStyle::LineJoin_Miter)
            {
                ls1.MiterSize = ls2.MiterSize = (Float)(stream->ReadU16()) / 256.0f;
            }
        }

        if (ls1.StyleFlags & GFxLineStyle::LineFlag_ComplexFill)
        {
            GFxFillStyle fs1, fs2;
            ReadMorphFillStyle(load, tag.TagType, fs1, fs2);

            ls1.SetComplexFill(fs1);
            ls1.Color = fs1.IsGradientFill() ? (*fs1.GetGradientData())[0].Color : GColor();
            ls2.SetComplexFill(fs2);
            ls2.Color = fs2.IsGradientFill() ? (*fs2.GetGradientData())[0].Color : GColor();
        }
        else
        {
            load->ReadRgbaTag(&ls1.Color, tag.TagType);
            load->ReadRgbaTag(&ls2.Color, tag.TagType);
        }
    }
    UInt beginShapeAbsOffset = (UInt)stream->Tell();
    UInt endShapeAbsOffset = (UInt)(endShapeBase + endShapeOffset);

    if (endShapeAbsOffset >= beginShapeAbsOffset)
    {
        stream->LogParseShape("GFxMorphCharacterDef, first shape:\n");

        pShape1->Read(load, tag.TagType, endShapeAbsOffset - beginShapeAbsOffset, false);

        stream->LogParseShape("GFxMorphCharacterDef, second shape:\n");

        stream->SetPosition(endShapeAbsOffset);
        pShape2->Read(load, tag.TagType, tag.TagDataOffset + tag.TagLength - endShapeAbsOffset, false);

        GFxFillStyleArray &fillStyles = shape.FillStyles;
        fillStyles.resize(Shape1FillStyles.size());
        for (i = 0; i < fillStyles.size(); i++)
        {
            GFxFillStyle &fs = fillStyles[i];
            GFxFillStyle &fs1 = Shape1FillStyles[i];

            fs.Type = fs1.Type;
            fs.pGradientData = 0;
            fs.pImage = 0;
        }
        shape.LineStyles.resize(Shape1LineStyles.size());

        unsigned rest1 = 0;
        unsigned rest2 = 0;

        GFxSwfPathData::PathsIterator pathIter1 = pShape1->GetNativePathsIterator();
        GFxSwfPathData::PathsIterator pathIter2 = pShape2->GetNativePathsIterator();

        Paths.resize(0);

        while (!pathIter1.IsFinished() || !pathIter2.IsFinished())
        {
            Paths.push_back(Path());

            if (rest1 == 0)
            {
                rest1 = pathIter1.GetEdgesCount();

                pathIter1.Skip();
            }
            if (rest2 == 0)
            {
                rest2 = pathIter2.GetEdgesCount();

                pathIter2.Skip();
            }

            if (rest1 == rest2)
            {
                Paths[Paths.size() - 1].Edges.resize(rest1);
                rest1 = 0;
                rest2 = 0;
            }
            else if (rest1 < rest2)
            {
                Paths[Paths.size() - 1].Edges.resize(rest1);
                rest2 -= rest1;
                rest1 = 0;
            }
            else
            {
                Paths[Paths.size() - 1].Edges.resize(rest2);
                rest1 -= rest2;
                rest2 = 0;
            }
        }
    }
}

// FUNCTION: 0x0095DC60
GRectF GFxMorphCharacterDef::GetRectBoundsLocal() const
{
    GRectF bounds;
    vf11_00948CD0(&bounds);
    return bounds;
}

// FUNCTION: 0x0095DC80
GFxMorphCharacterDef::~GFxMorphCharacterDef()
{
    pShape2->Release();
    pShape1->Release();
    delete pMesh;
}

// FUNCTION: 0x0095DD50 GFxMorphCharacterDef::`scalar deleting destructor'

GFxMorphCharacterDef::Edge::Edge() : Cx(0), Cy(0), Ax(0), Ay(0)
{
}

// FUNCTION: 0x0095BAC0 GFxResourcePtr<GFxImageResource>::operator=
// FUNCTION: 0x0095CEE0 std::garray<GFxMorphCharacterDef::Edge>::resize_impl
// FUNCTION: 0x0095D130 std::garray_base<GFxMorphCharacterDef::Edge,std::garray<GFxMorphCharacterDef::Edge> >::operator=
// FUNCTION: 0x0095D1C0 std::garray_base<GFxFillStyle,std::garray<GFxFillStyle> >::push_back
// FUNCTION: 0x0095D220 std::garray<GFxMorphCharacterDef::Path>::resize_impl

// FUNCTION: 0x0095BA50
void GFxMorphCharacterDef::Edge::AddForTessellation(GCompoundShape *pcompoundShape) const
{
    pcompoundShape->AddCurve(Cx, Cy, Ax, Ay);
}

// FUNCTION: 0x0095BB00
void GFxMorphCharacterDef::Path::AddForTessellation(GCompoundShape *pcompoundShape) const
{
    // the shape's style indices are zero-based
    pcompoundShape->BeginPath(Fill0 - 1, Fill1 - 1, Line - 1, Ax, Ay);
    UInt count = (UInt)Edges.size();
    for (UInt i = 0; i < count; i++)
        Edges[i].AddForTessellation(pcompoundShape);
}

// FUNCTION: 0x0095D190
void GFxMorphCharacterDef::Path::Reset(Float ax, Float ay, UInt fill0, UInt fill1, UInt line)
{
    Ax = ax;
    Ay = ay;
    Fill0 = fill0;
    Fill1 = fill1;
    Line = line;
    Edges.resize(0);
}

// FUNCTION: 0x0095D1F0
GFxMorphCharacterDef::Path::Path() : NewShape(false)
{
    Reset(0, 0, 0, 0, 0);
}

// FUNCTION: 0x0095DB60
GFxMorphCharacterDef::GFxMorphCharacterDef() : LastRatio(-1.0f), pMesh(0)
{
    pShape1 = new GFxConstShapeNoStyles();
    pShape2 = new GFxConstShapeNoStyles();
}

