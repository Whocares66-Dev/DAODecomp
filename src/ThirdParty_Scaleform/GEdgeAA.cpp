// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GEdgeAA.h"

#ifndef GFC_NO_FXPLAYER_EDGEAA

const unsigned GEdgeAA::VertexIdx[6] = {0, 1, 2, 0, 1, 2};

static __forceinline float EdgeDistance(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

static __forceinline bool IntersectOffsetSegments(float x0, float y0, float x1, float y1, float x2, float y2, float x3,
                                                  float y3, float *outX, float *outY, float epsilon)
{
    float det = (x1 - x0) * (y3 - y2) - (y1 - y0) * (x3 - x2);
    if (fabsf(det) < epsilon)
    {
        *outX = x0 * 0.25 + x1 * 0.25 + x2 * 0.25 + x3 * 0.25;
        *outY = y0 * 0.25 + y1 * 0.25 + y2 * 0.25 + y3 * 0.25;
        return false;
    }

    float num = (y0 - y2) * (x3 - x2) - (x0 - x2) * (y3 - y2);
    float t = num / det;
    *outX = x0 + t * (x1 - x0);
    *outY = y0 + t * (y1 - y0);
    return true;
}

static __forceinline float EdgeDistance(const GEdgeAA::VertexType &a, const GEdgeAA::VertexType &b)
{
    float dx = b.x - a.x, dy = b.y - a.y;
    return sqrtf(dx * dx + dy * dy);
}

// FUNCTION: 0x009F19C0 GMath2D::CalcPointToSegmentPos
template GCoordType GMath2D::CalcPointToSegmentPos<GEdgeAA::VertexType, GEdgeAA::VertexType>(
    const GEdgeAA::VertexType &, const GEdgeAA::VertexType &, const GEdgeAA::VertexType &);

// FUNCTION: 0x009F1A60 GEdgeAA::TriangleLess::operator()

// FUNCTION: 0x009F1B40
void GEdgeAA::calcIntersectionPoint(GCoordType width, GCoordType limit, unsigned start, unsigned end, GCoordType *outX,
                                    GCoordType *outY) const
{
    const VertexType p0 = triangleVertex(FanEdges[start], 0);
    const VertexType p1 = triangleVertex(FanEdges[start], 1);
    const VertexType p2 = triangleVertex(FanEdges[end], 0);
    const VertexType p3 = triangleVertex(FanEdges[end], 1);

    float len1 = EdgeDistance(p0, p1);
    float len2 = EdgeDistance(p2, p3);
    float ox = width * (p1.y - p0.y) / len1;
    float oy = width * (p0.x - p1.x) / len1;
    float ox2 = width * (p3.y - p2.y) / len2;
    float oy2 = width * (p2.x - p3.x) / len2;

    if (IntersectOffsetSegments(p0.x + ox, p0.y + oy, p1.x + ox, p1.y + oy, p2.x + ox2, p2.y + oy2, p3.x + ox2,
                                p3.y + oy2, outX, outY, (len1 + len2) * 0.01f))
    {
        float d = EdgeDistance(*outX, *outY, p1.x, p1.y);
        if (len1 < len2)
            len1 = len2;
        if (limit > len1)
            limit = len1;
        if (d > limit)
        {
            float f = limit / d;
            *outX = f * (*outX - p1.x) + p1.x;
            *outY = p1.y + (*outY - p1.y) * f;
        }
    }
    else
    {
        if (len1 > len2)
        {
            *outX = p1.x + ox;
            *outY = p1.y + oy;
        }
        else
        {
            *outX = p2.x + ox2;
            *outY = p2.y + oy2;
        }
    }
}

// FUNCTION: 0x009F20E0
void GEdgeAA::correctCrossIntersection(const VertexType &iniVer, const MeshTriType &tri, unsigned triVerIdx,
                                       VertexType *newVer, GCoordType width) const
{
    GUNUSED(width);

    const VertexType &v1 = Vertices[tri.newVer[VertexIdx[triVerIdx + 1]]];
    const VertexType &v2 = Vertices[tri.newVer[VertexIdx[triVerIdx + 2]]];

    if (GMath2D::CrossProduct(*newVer, v1, v2) < -0.1)
        return;

    GCoordType x, y;
    GCoordType epsilon =
        (fabsf(iniVer.x - newVer->x) + fabsf(iniVer.y - newVer->y) + fabsf(v1.x - v2.x) + fabsf(v1.y - v2.y)) *
        (GCoordType)0.01; // the exe scales by 0.01f here, not G_IntersectionEpsilonAA
    if (GMath2D::CalcIntersection(iniVer, *newVer, v1, v2, &x, &y, epsilon))
    {
        x += (iniVer.x - x) * (GCoordType)0.25;
        y += (iniVer.y - y) * (GCoordType)0.25;
        newVer->x = x;
        newVer->y = y;
    }
}

// FUNCTION: 0x009F22F0 GPodBVector<unsigned int,6>::removeAt
template void GPodBVector<unsigned>::removeAt(unsigned);

// FUNCTION: 0x009F2350 GPodBVector<GEdgeAA::MeshTriType,6>::allocateBlock
template void GPodBVector<GEdgeAA::MeshTriType>::allocateBlock(unsigned);

// FUNCTION: 0x009F23C0 GAlg::QuickSort<GPodVector<unsigned int>,GEdgeAA::EdgeIdxLess>

// FUNCTION: 0x009F2750 GAlg::ReverseContainer
template void GAlg::ReverseContainer<GPodBVector<int> >(GPodBVector<int> &);

// FUNCTION: 0x009F27A0 GAlg::LowerBound
template unsigned GAlg::LowerBound<GPodVector<unsigned>, GEdgeAA::EdgeType, GEdgeAA::EdgeLess>(
    const GPodVector<unsigned> &, const GEdgeAA::EdgeType &, GEdgeAA::EdgeLess);

// FUNCTION: 0x009F2830 GMath2D::ShrinkTriangle
template bool GMath2D::ShrinkTriangle<GEdgeAA::VertexType>(GEdgeAA::VertexType *, GEdgeAA::VertexType *,
                                                           GEdgeAA::VertexType *, GCoordType, GCoordType);

// FUNCTION: 0x009F2E40 GAlg::QuickSort<GPodBVector<GEdgeAA::TriangleType>,GEdgeAA::TriangleLess>
template void GAlg::QuickSort<GPodBVector<GEdgeAA::TriangleType>, GEdgeAA::TriangleLess>(
    GPodBVector<GEdgeAA::TriangleType> &, GEdgeAA::TriangleLess, int);

// FUNCTION: 0x009F33A0
int GEdgeAA::findAdjacentTriangle(unsigned eiArg) const
{
    EdgeType wanted;
    wanted.v1 = Edges[eiArg].v2;
    wanted.v2 = Edges[eiArg].v1;
    EdgeLess ordering(Vertices, Edges);
    unsigned at = GAlg::LowerBound(EdgeIdx, wanted, ordering);
    if (at >= EdgeIdx.size())
        return -1;
    const EdgeType &hit = Edges[EdgeIdx[at]];
    if (hit.v1 != wanted.v1 || hit.v2 != wanted.v2)
        return -1;
    return hit.tri;
}

// FUNCTION: 0x009F3430
void GEdgeAA::SortTrianglesByStyle()
{
    for (unsigned t = 0; t < Triangles.size(); t++)
    {
        TriangleType &tri = Triangles[t];
        if (Vertices[tri.v2].id < Vertices[tri.v1].id)
            GAlg::SwapElements(tri.v2, tri.v1);
        if (Vertices[tri.v3].id < Vertices[tri.v2].id)
            GAlg::SwapElements(tri.v3, tri.v2);
        if (Vertices[tri.v2].id < Vertices[tri.v1].id)
            GAlg::SwapElements(tri.v2, tri.v1);
    }
    TriangleLess ordering(Vertices);
    GAlg::QuickSort(Triangles, ordering);
}

// FUNCTION: 0x009F3530
void GEdgeAA::buildAdjacencyTable()
{
    EdgeIdx.allocate(Edges.size());
    for (unsigned e = 0; e < Edges.size(); e++)
        EdgeIdx[e] = e;
    EdgeIdxLess ordering(Vertices, Edges);
    GAlg::QuickSort(EdgeIdx, ordering);

    for (unsigned t = 0; t < MeshTriangles.size(); t++)
    {
        MeshTriType &tri = MeshTriangles[t];
        unsigned first = tri.startEdge;
        tri.adjTri[0] = findAdjacentTriangle(first);
        tri.adjTri[1] = findAdjacentTriangle(first + 1);
        tri.adjTri[2] = findAdjacentTriangle(first + 2);
    }
}

// FUNCTION: 0x009F3600
void GEdgeAA::AddVertex(const GPointType &vArg)
{
    VertexType fresh;
    fresh.id = -1;
    fresh.x = vArg.x;
    fresh.y = vArg.y;
    Vertices.add(fresh);
}

// FUNCTION: 0x009F3660
void GEdgeAA::AddTriangle(unsigned v1Arg, unsigned v2Arg, unsigned v3Arg, unsigned styleArg)
{
    EdgeType eVar;
    MeshTriType triVar;

    triVar.iniVer[0] = v1Arg;
    triVar.iniVer[1] = v2Arg;
    triVar.iniVer[2] = v3Arg;
    triVar.newVer[0] = v1Arg;
    triVar.newVer[1] = v2Arg;
    triVar.newVer[2] = v3Arg;

    triVar.startEdge = Edges.size();
    triVar.adjTri[0] = triVar.adjTri[1] = triVar.adjTri[2] = -1;
    triVar.extVer[0] = triVar.extVer[1] = triVar.extVer[2] = -1;
    triVar.edgeStat[0] = triVar.edgeStat[1] = triVar.edgeStat[2] = 0;
    triVar.style = styleArg;

    eVar.tri = MeshTriangles.size() << 2;
    eVar.v1 = v1Arg;
    eVar.v2 = v2Arg;
    Edges.add(eVar);
    eVar.tri++;
    eVar.v1 = v2Arg;
    eVar.v2 = v3Arg;
    Edges.add(eVar);
    eVar.tri++;
    eVar.v1 = v3Arg;
    eVar.v2 = v1Arg;
    Edges.add(eVar);

    MeshTriangles.add(triVar);
}

// FUNCTION: 0x009F37E0
bool GEdgeAA::buildEdgesFan(unsigned triIdxArg)
{
    int adjStartVar = triIdxArg;
    int adjVar = adjStartVar;
    int adj1Var, adj2Var;
    bool cyclicVar = false;
    int lastEdgeVar = 0x7FFFFFFF;
    unsigned lastIdxVar = 0;

    FanEdges.removeAll();
    for (;;)
    {
        FanEdges.add(adj1Var = adjVar);
        FanEdges.add(adj2Var = adjVar = triangleNextIdx(adjVar, 2));
        if (adj1Var == lastEdgeVar || adj2Var == lastEdgeVar)
        {

            FanEdges.removeAll();
            return true;
        }

        adjVar = adjacentTriangle(adjVar);
        if (adjVar == adjStartVar)
        {
            cyclicVar = true;
            break;
        }
        if (adjVar < 0)
        {
            break;
        }
        lastEdgeVar = FanEdges[lastIdxVar++];
    }

    GAlg::ReverseContainer(FanEdges);
    if (cyclicVar)
    {
        return true;
    }

    adjVar = adjStartVar;
    for (;;)
    {
        adjVar = adjacentTriangle(adjVar);
        if (adjVar < 0)
        {
            break;
        }
        FanEdges.add(adj1Var = adjVar);
        FanEdges.add(adj2Var = adjVar = triangleNextIdx(adjVar, 1));
        if (adj1Var == lastEdgeVar || adj2Var == lastEdgeVar)
        {

            FanEdges.removeAll();
            return true;
        }
        lastEdgeVar = FanEdges[lastIdxVar++];
    }
    return false;
}

// FUNCTION: 0x009F3A00
void GEdgeAA::ProcessEdges(GCoordType widthArg, AA_Method aaMethodArg)
{
    unsigned iVar, jVar, kVar;

    Triangles.removeAll();
    buildAdjacencyTable();

    if (widthArg >= 0)
    {
        return;
    }

    if (aaMethodArg == AA_OuterEdges)
    {
        widthArg *= 2;
    }

    GCoordType limVar = fabsf(widthArg) * GetIntersectionMiterLimit();

    for (iVar = 0; iVar < MeshTriangles.size(); iVar++)
    {
        const MeshTriType &triVar = MeshTriangles[iVar];
        for (jVar = 0; jVar < 3; jVar++)
        {
            if ((triVar.edgeStat[jVar] & EdgeModified) == 0)
            {
                bool cyclicVar = buildEdgesFan((iVar << 2) + jVar);

                if (FanEdges.size() == 0)
                {
                    continue;
                }

                if (cyclicVar && MeshTriangles[FanEdges[0] >> 2].style == MeshTriangles[FanEdges.last() >> 2].style)
                {

                    continue;
                }

                GCoordType xVar, yVar;
                unsigned newVerIdxVar;
                unsigned adjValVar;
                TmpStarVer.removeAll();
                const VertexType &centerVar = Vertices[triVar.iniVer[jVar]];

                if (!cyclicVar)
                {

                    calcIntersectionPoint(-widthArg, limVar, 0, FanEdges.size() - 1, &xVar, &yVar);

                    newVerIdxVar = Vertices.size();
                    Vertices.add(VertexType(xVar, yVar));
                    TmpStarVer.add(newVerIdxVar);

                    adjValVar = FanEdges[0];
                    MeshTriangles[adjValVar >> 2].extVer[VertexIdx[(adjValVar & 3) + 1]] = newVerIdxVar;

                    adjValVar = FanEdges.last();
                    MeshTriangles[adjValVar >> 2].extVer[adjValVar & 3] = newVerIdxVar;
                }

                if (aaMethodArg != AA_OuterEdges)
                {
                    if (aaMethodArg == AA_AllEdges)
                    {
                        unsigned startVar, endVar;
                        for (startVar = 0; startVar < FanEdges.size();)
                        {
                            const MeshTriType &t1Var = MeshTriangles[FanEdges[startVar] >> 2];
                            for (endVar = startVar + 1; endVar < FanEdges.size(); endVar++)
                            {
                                if (t1Var.style != MeshTriangles[FanEdges[endVar] >> 2].style)
                                {
                                    break;
                                }
                            }

                            calcIntersectionPoint(widthArg, limVar, startVar, endVar - 1, &xVar, &yVar);
                            newVerIdxVar = Vertices.size();
                            Vertices.add(VertexType(xVar, yVar));
                            TmpStarVer.add(newVerIdxVar);
                            VertexType &newVerVar = Vertices.last();
                            for (kVar = startVar; kVar < endVar; kVar += 2)
                            {
                                unsigned triVerIdxVar = triangleNextIdx(FanEdges[kVar], 1);
                                MeshTriType &t2Var = MeshTriangles[triVerIdxVar >> 2];
                                correctCrossIntersection(Vertices[triVar.iniVer[jVar]], t2Var, triVerIdxVar & 3,
                                                         &newVerVar, -widthArg);
                                t2Var.newVer[triVerIdxVar & 3] = newVerIdxVar;
                                t2Var.edgeStat[triVerIdxVar & 3] |= EdgeModified;
                            }
                            startVar = endVar;
                        }
                    }
                    else
                    {

                        for (kVar = 0; kVar < FanEdges.size(); kVar += 2)
                        {
                            MeshTriType &t1Var = MeshTriangles[FanEdges[kVar] >> 2];
                            unsigned triVerIdxVar = triangleNextIdx(FanEdges[kVar], 1) & 3;
                            if (t1Var.newVer[triVerIdxVar] == t1Var.iniVer[triVerIdxVar])
                            {
                                VertexType v1Var = Vertices[t1Var.iniVer[0]];
                                VertexType v2Var = Vertices[t1Var.iniVer[1]];
                                VertexType v3Var = Vertices[t1Var.iniVer[2]];

                                if (GMath2D::ShrinkTriangle(&v1Var, &v2Var, &v3Var, widthArg, G_IntersectionEpsilonAA))
                                {
                                    t1Var.newVer[0] = Vertices.size();
                                    Vertices.add(v1Var);
                                    t1Var.newVer[1] = Vertices.size();
                                    Vertices.add(v2Var);
                                    t1Var.newVer[2] = Vertices.size();
                                    Vertices.add(v3Var);
                                }
                                else
                                {
                                    t1Var.newVer[0] = t1Var.newVer[1] = t1Var.newVer[2] = Vertices.size();
                                    Vertices.add(v1Var);
                                }
                            }
                            t1Var.edgeStat[triVerIdxVar] |= EdgeModified;
                            TmpStarVer.add(t1Var.newVer[triVerIdxVar]);
                        }
                    }

                    while (TmpStarVer.size() > 2)
                    {
                        GCoordType maxDistVar = 0;
                        unsigned maxIdxVar = 0;
                        unsigned sVar = TmpStarVer.size();
                        for (kVar = 0; kVar < sVar; kVar++)
                        {
                            GCoordType dVar = EdgeDistance(Vertices[TmpStarVer[kVar]], centerVar);
                            if (dVar > maxDistVar)
                            {
                                maxDistVar = dVar;
                                maxIdxVar = kVar;
                            }
                        }
                        unsigned i1Var = (maxIdxVar + sVar - 1) % sVar;
                        unsigned i2Var = maxIdxVar;
                        unsigned i3Var = (maxIdxVar + 1) % sVar;

                        TriangleType srVar;
                        srVar.v1 = TmpStarVer[i1Var];
                        srVar.v2 = TmpStarVer[i2Var];
                        srVar.v3 = TmpStarVer[i3Var];
                        Triangles.add(srVar);
                        TmpStarVer.removeAt(maxIdxVar);
                    }
                }
            }
        }
    }

    for (iVar = 0; iVar < MeshTriangles.size(); iVar++)
    {
        MeshTriType &t1Var = MeshTriangles[iVar];
        TriangleType trVar;
        if (t1Var.newVer[0] != t1Var.newVer[1] && t1Var.newVer[1] != t1Var.newVer[2] &&
            t1Var.newVer[2] != t1Var.newVer[0])
        {
            trVar.v1 = t1Var.newVer[0];
            trVar.v2 = t1Var.newVer[1];
            trVar.v3 = t1Var.newVer[2];
            Triangles.add(trVar);
        }

        for (jVar = 0; jVar < 3; jVar++)
        {
            Vertices[t1Var.newVer[jVar]].id = t1Var.style;
            if ((t1Var.edgeStat[jVar] & TrapezoidEmitted) == 0)
            {
                int adjVar = t1Var.adjTri[jVar];
                int v1Var, v2Var, v3Var, v4Var;

                if (adjVar < 0)
                {

                    v3Var = t1Var.extVer[VertexIdx[jVar + 1]];
                    v4Var = t1Var.extVer[jVar];
                    if (v3Var >= 0 && v4Var >= 0)
                    {
                        v1Var = triangleNewVerIdx((iVar << 2) | jVar);
                        v2Var = triangleNewVerIdx((iVar << 2) | jVar, 1);

                        trVar.v1 = v1Var;
                        trVar.v2 = v2Var;
                        trVar.v3 = v4Var;
                        Triangles.add(trVar);

                        trVar.v1 = v4Var;
                        trVar.v2 = v2Var;
                        trVar.v3 = v3Var;
                        Triangles.add(trVar);
                    }
                }
                else
                {

                    MeshTriType &t2Var = MeshTriangles[adjVar >> 2];
                    if (t2Var.style != t1Var.style || aaMethodArg == AA_AllTriangles)
                    {
                        v1Var = triangleNewVerIdx((iVar << 2) | jVar);
                        v2Var = triangleNewVerIdx((iVar << 2) | jVar, 1);
                        v3Var = triangleNewVerIdx(adjVar);
                        v4Var = triangleNewVerIdx(adjVar, 1);

                        trVar.v1 = v1Var;
                        trVar.v2 = v2Var;
                        trVar.v3 = v4Var;
                        Triangles.add(trVar);

                        trVar.v1 = v4Var;
                        trVar.v2 = v2Var;
                        trVar.v3 = v3Var;
                        Triangles.add(trVar);
                        t2Var.edgeStat[adjVar & 3] |= TrapezoidEmitted;
                    }
                }
                t1Var.edgeStat[jVar] |= TrapezoidEmitted;
            }
        }
    }
}

#endif
