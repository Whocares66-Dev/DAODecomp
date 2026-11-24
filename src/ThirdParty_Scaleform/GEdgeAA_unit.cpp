// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GEdgeAA.h"

#ifndef GFC_NO_FXPLAYER_EDGEAA

const unsigned GEdgeAA::VertexIdx[6] = {0, 1, 2, 0, 1, 2 };

// FUNCTION: 0x009F3600
void GEdgeAA::AddVertex(const GPointType& vArg)
{
    VertexType tvVar;
    tvVar.x = vArg.x;
    tvVar.y = vArg.y;
    tvVar.id = -1;
    Vertices.add(tvVar);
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
    triVar.adjTri[0] =
    triVar.adjTri[1] =
    triVar.adjTri[2] = -1;
    triVar.extVer[0] =
    triVar.extVer[1] =
    triVar.extVer[2] = -1;
    triVar.edgeStat[0] =
    triVar.edgeStat[1] =
    triVar.edgeStat[2] = 0;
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

// FUNCTION: 0x009F3530
void GEdgeAA::buildAdjacencyTable()
{
    EdgeIdx.allocate(Edges.size());
    unsigned iVar;
    for(iVar = 0; iVar < Edges.size(); iVar++)
    {
        EdgeIdx[iVar] = iVar;
    }
    EdgeIdxLess edgeLessVar(Vertices, Edges);
    GAlg::QuickSort(EdgeIdx, edgeLessVar);

    for(iVar = 0; iVar < MeshTriangles.size(); iVar++)
    {
        MeshTriType& triVar = MeshTriangles[iVar];
        triVar.adjTri[0] = findAdjacentTriangle(triVar.startEdge);
        triVar.adjTri[1] = findAdjacentTriangle(triVar.startEdge + 1);
        triVar.adjTri[2] = findAdjacentTriangle(triVar.startEdge + 2);
    }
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
    for(;;)
    {
        FanEdges.add(adj1Var = adjVar);
        FanEdges.add(adj2Var = adjVar = triangleNextIdx(adjVar, 2));
        if(adj1Var == lastEdgeVar || adj2Var == lastEdgeVar)
        {

            FanEdges.removeAll();
            return true;
        }

        adjVar = adjacentTriangle(adjVar);
        if(adjVar == adjStartVar)
        {
            cyclicVar = true;
            break;
        }
        if(adjVar < 0)
        {
            break;
        }
        lastEdgeVar = FanEdges[lastIdxVar++];
    }

    GAlg::ReverseContainer(FanEdges);
    if(cyclicVar)
    {
        return true;
    }

    adjVar = adjStartVar;
    for(;;)
    {
        adjVar = adjacentTriangle(adjVar);
        if(adjVar < 0)
        {
            break;
        }
        FanEdges.add(adj1Var = adjVar);
        FanEdges.add(adj2Var = adjVar = triangleNextIdx(adjVar, 1));
        if(adj1Var == lastEdgeVar || adj2Var == lastEdgeVar)
        {

            FanEdges.removeAll();
            return true;
        }
        lastEdgeVar = FanEdges[lastIdxVar++];
    }
    return false;
}

// FUNCTION: 0x009F33A0
int GEdgeAA::findAdjacentTriangle(unsigned eiArg) const
{
    EdgeType eVar;
    eVar.v1 = Edges[eiArg].v2;
    eVar.v2 = Edges[eiArg].v1;
    EdgeLess edgeLessVar(Vertices, Edges);
    unsigned osVar = GAlg::LowerBound(EdgeIdx, eVar, edgeLessVar);
    if(osVar < EdgeIdx.size())
    {
        const EdgeType& e2Var = Edges[EdgeIdx[osVar]];
        if(e2Var.v1 == eVar.v1 && e2Var.v2 == eVar.v2)
        {
            return e2Var.tri;
        }
    }
    return -1;
}

// FUNCTION: 0x009F3A00
void GEdgeAA::ProcessEdges(GCoordType widthArg, AA_Method aaMethodArg)
{
    unsigned iVar, jVar, kVar;

    Triangles.removeAll();
    buildAdjacencyTable();

    if(widthArg >= 0)
    {
        return;
    }

    if(aaMethodArg == AA_OuterEdges)
    {
        widthArg *= 2;
    }

    GCoordType limVar = fabsf(widthArg) * GetIntersectionMiterLimit();

    for(iVar = 0; iVar < MeshTriangles.size(); iVar++)
    {
        const MeshTriType& triVar = MeshTriangles[iVar];
        for(jVar = 0; jVar < 3; jVar++)
        {
            if((triVar.edgeStat[jVar] & EdgeModified) == 0)
            {
                bool cyclicVar = buildEdgesFan((iVar << 2) + jVar);

                if(FanEdges.size() == 0)
                {
                    continue;
                }

                if(cyclicVar &&
                MeshTriangles[FanEdges[0] >> 2].style ==
                MeshTriangles[FanEdges.last() >> 2].style)
                {

                    continue;
                }

                GCoordType xVar, yVar;
                unsigned newVerIdxVar;
                unsigned adjValVar;
                TmpStarVer.removeAll();
                const VertexType& centerVar = Vertices[triVar.iniVer[jVar]];

                if(!cyclicVar)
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

                if(aaMethodArg != AA_OuterEdges)
                {
                    if(aaMethodArg == AA_AllEdges)
                    {
                        unsigned startVar, endVar;
                        for(startVar = 0; startVar < FanEdges.size(); )
                        {
                            const MeshTriType& t1Var = MeshTriangles[FanEdges[startVar] >> 2];
                            for(endVar = startVar + 1; endVar < FanEdges.size(); endVar++)
                            {
                                if(t1Var.style != MeshTriangles[FanEdges[endVar] >> 2].style)
                                {
                                    break;
                                }
                            }

                            calcIntersectionPoint(widthArg, limVar, startVar, endVar - 1, &xVar, &yVar);
                            newVerIdxVar = Vertices.size();
                            Vertices.add(VertexType(xVar, yVar));
                            TmpStarVer.add(newVerIdxVar);
                            VertexType& newVerVar = Vertices.last();
                            for(kVar = startVar; kVar < endVar; kVar += 2)
                            {
                                unsigned triVerIdxVar = triangleNextIdx(FanEdges[kVar], 1);
                                MeshTriType& t2Var = MeshTriangles[triVerIdxVar >> 2];
                                correctCrossIntersection(Vertices[triVar.iniVer[jVar]],
                                t2Var,
                                triVerIdxVar & 3,
                                &newVerVar,
                                -widthArg);
                                t2Var.newVer[triVerIdxVar & 3] = newVerIdxVar;
                                t2Var.edgeStat[triVerIdxVar & 3] |= EdgeModified;
                            }
                            startVar = endVar;
                        }
                    }
                    else
                    {

                        for(kVar = 0; kVar < FanEdges.size(); kVar += 2)
                        {
                            MeshTriType& t1Var = MeshTriangles[FanEdges[kVar] >> 2];
                            unsigned triVerIdxVar = triangleNextIdx(FanEdges[kVar], 1) & 3;
                            if(t1Var.newVer[triVerIdxVar] == t1Var.iniVer[triVerIdxVar])
                            {
                                VertexType v1Var = Vertices[t1Var.iniVer[0]];
                                VertexType v2Var = Vertices[t1Var.iniVer[1]];
                                VertexType v3Var = Vertices[t1Var.iniVer[2]];

                                if(GMath2D::ShrinkTriangle(&v1Var, &v2Var, &v3Var, widthArg, G_IntersectionEpsilonAA))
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

                    while(TmpStarVer.size() > 2)
                    {
                        GCoordType maxDistVar = 0;
                        unsigned maxIdxVar = 0;
                        unsigned sVar = TmpStarVer.size();
                        for(kVar = 0; kVar < sVar; kVar++)
                        {
                            GCoordType dVar = GMath2D::CalcDistance(Vertices[TmpStarVer[kVar]],
                            centerVar);
                            if(dVar > maxDistVar)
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

    for(iVar = 0; iVar < MeshTriangles.size(); iVar++)
    {
        MeshTriType& t1Var = MeshTriangles[iVar];
        TriangleType trVar;
        if(t1Var.newVer[0] != t1Var.newVer[1] &&
        t1Var.newVer[1] != t1Var.newVer[2] &&
        t1Var.newVer[2] != t1Var.newVer[0])
        {
            trVar.v1 = t1Var.newVer[0];
            trVar.v2 = t1Var.newVer[1];
            trVar.v3 = t1Var.newVer[2];
            Triangles.add(trVar);
        }

        for(jVar = 0; jVar < 3; jVar++)
        {
            Vertices[t1Var.newVer[jVar]].id = t1Var.style;
            if((t1Var.edgeStat[jVar] & TrapezoidEmitted) == 0)
            {
                int adjVar = t1Var.adjTri[jVar];
                int v1Var, v2Var, v3Var, v4Var;

                if(adjVar < 0)
                {

                    v3Var = t1Var.extVer[VertexIdx[jVar + 1]];
                    v4Var = t1Var.extVer[jVar];
                    if(v3Var >= 0 && v4Var >= 0)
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

                    MeshTriType& t2Var = MeshTriangles[adjVar >> 2];
                    if(t2Var.style != t1Var.style || aaMethodArg == AA_AllTriangles)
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

// FUNCTION: 0x009F3430
void GEdgeAA::SortTrianglesByStyle()
{
    unsigned iVar;

    for(iVar = 0; iVar < Triangles.size(); iVar++)
    {
        TriangleType& triVar = Triangles[iVar];
        if(Vertices[triVar.v2].id < Vertices[triVar.v1].id) GAlg::SwapElements(triVar.v2, triVar.v1);
        if(Vertices[triVar.v3].id < Vertices[triVar.v2].id) GAlg::SwapElements(triVar.v3, triVar.v2);
        if(Vertices[triVar.v2].id < Vertices[triVar.v1].id) GAlg::SwapElements(triVar.v2, triVar.v1);
    }

    TriangleLess triangleLessVar(Vertices);
    GAlg::QuickSort(Triangles, triangleLessVar);
}

#endif
